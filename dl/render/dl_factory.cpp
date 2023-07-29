#include "dl_factory.h"
#include "..\io\dl_file.h"
#include "..\dl_time.h"


namespace dl
{
//必须是正方形
constexpr unsigned SIZE_TEXTURE_2D = 4096;
constexpr Size SIZE_TEXTURE_2D_SIZE = { SIZE_TEXTURE_2D, SIZE_TEXTURE_2D };
//动态纹理数
//constexpr size_t NUM_TEXTURE_DYNAMIC = 4;


class Model;
class BoneAnimation;
class Image;
class FactoryImp
{
public:
	//--------------------------------Model------------------------------
	//返回模型id，失败返回0为默认
	size_t _get_model_id(std::string_view name)
	{
		auto iter = _mapName2Model.find(std::string{ name });
		if (iter == _mapName2Model.end())
		{
			log_err("未知模型名称: {}", name);
			return 0;
		}
		return iter->second;
	}
	//创建 模型蒙皮动画实例，没有返回nullptr
	BoneAnimation* _create_model_bone_animation(std::string_view name);

	std::unordered_map<std::string, std::size_t> _mapName2Model;//模型名字 -> id
	std::vector<std::vector<Model*>> _allMulModel;//可绘制实例
	ModelCache _modelCache;//模型缓存信息

	//---------------------------Sprite----------------------------
	//{文件路径, meta} -> 多个{文件路径, index, rect, anchor}
	struct SheetNode
	{
		std::string _pathName;//图像路径
		std::size_t _index;//在图像的编号（根据meta文件，自动拆分或手动指定的编号）
		RectU _rect;//在图像的区域
		Point _anchor;//锚点
	};
	//合并图集时生成 vector下标为所在纹理
	struct SheetNodeTarget
	{
		SheetNode _sheetNode;
		PointU _lt;//所在纹理位置
	};
	//精灵信息（创建一个精灵必要的信息，通过SpriteID获得）
	struct SpriteInfo
	{
		RectU _rect;//在大图区域
		UV _uv[4];//计算出的uv
		Color _color;//默认颜色
		Point _anchor;//锚点
	};

	SpriteID _idTrans;//半透明图像注册起始 id
	SpriteID _idSolid;//纯色 id
	SpriteID _idSolidTrans;//半透明纯色 id
	std::size_t _numTexStatic;//静态纹理数量

	//{SpriteID} -> {SpriteInfo}
	std::vector<std::vector<SpriteInfo>> _allSpriteInfo;
	//{精灵图像名字，精灵下标} -> {SpriteID}
	std::unordered_map<std::string, std::vector<SpriteID>> _mapName2SpriteID;
	//计算uv
	void _rect_to_uv(const RectU& rect, Position* uv);

	//保存2d信息
	void _save_sprite_info(std::string_view path_name);
	bool _load_sprite_info(std::string_view path_name);

	//返回精灵信息，失败返回nullptr
	SpriteInfo* _get_sprite_info(const SpriteID& spr_id)
	{
		if (spr_id._tex < _allSpriteInfo.size())
		{
			auto& iter = _allSpriteInfo[spr_id._tex];
			if (spr_id._rect < iter.size())
				return &iter[spr_id._rect];
		}
		return nullptr;
	}

	//----------------------------text--------------------------
	//字符精灵
	struct CharSprite
	{
		struct
		{
			size_t _idTex;
			RectU _rect;//在大图区域
			Position _uv[4];//计算出的uv
		}_data[2];//非描边 和 描边
		Position _anchor;//锚点（相对于基线）
		float _advance;//步进
	};
	//CharInfo -> CharSprite
	std::unordered_map<CharInfo, CharSprite, CharInfoHash> _hashCharImage;

	using TexPack = TexturePack::Dynamic<2>;
	//动态纹理使用区域
	std::vector<TexPack> _allTexPack;

	//注册一个图像（内部使用）
	//返回tex_id和纹理区域，不存在rect_id
	//绘制之前批量提交
	bool _reg_image(Image* image, std::size_t& id_tex, RectU& rect);
};


void Factory::LoadModel(std::string_view path_name, std::string_view name)
{
	//-------------------------资源名字防止重复-----------------------
	std::string path_name_real;
	std::string res_name;
	if (!String::GetPathAndRes(_strPathModel, path_name, path_name_real, res_name, name))
		return;

	auto iter = _imp->_mapName2Model.find(res_name);
	if (iter != _imp->_mapName2Model.end())
	{
		log_err("资源名字已经存在：{}，id：{}", res_name, iter->second);
		return;
	}
	//-------------------------判断从文件还是从缓存读取-----------------------
	bool b_read_cache;//是否从缓存读取
	bool b_exist = File::IsExist(path_name_real);//文件是否存在
	ModelCache::Node* cache_node = _imp->_modelCache.Get(path_name_real);//缓存是否存在
	if(!b_exist && !cache_node)
	{//不存在
		log_err("加载模型失败（文件不存在，并且没有缓存文件）：{}", path_name_real);
		return;
	}
	if (!b_exist && cache_node)
	{//不存在，缓冲文件存在
		b_read_cache = true;
	}
	else if (b_exist && cache_node)
	{//都存在，则比较 校验值
		uint32_t crc32 = File::GetCrc32(path_name_real);
		if (crc32 == cache_node->_crc32)
			b_read_cache = true;
		else
		{
			cache_node->_crc32 = crc32;//更新
			b_read_cache = false;
		}
	}
	else
	{//只文件存在
		b_read_cache = false;
		cache_node = _imp->_modelCache.Add(path_name_real);
		if (!cache_node)
		{
			log_err(format("添加缓存文件失败：{}", path_name_real));
			return;
		}
		cache_node->_crc32 = FileGetCrc32(path_name_real);
	}

	FloatTime t0 = g_time->GetCurrent();
	std::vector<Model*> mul_model;
	if (b_read_cache)
	{
		//加载所有子模型
		for (std::string& str : cache_node->_allSub)
		{
			//加载model_object
			ModelObject* model_object = new ModelObject;
			model_object->Load(str);
			//model_object -> model
			Model* model = g_vk->CreateModel(model_object);
			delete model_object;
			//记录model
			mul_model.push_back(model);
		}
		assert(!mul_model.empty());
		size_t id = _imp->_allMulModel.size();
		_imp->_mapName2Model[res_name] = id;
		_imp->_allMulModel.push_back(mul_model);
	}
	else
	{//从文件加载
		vector<ModelObject*> mul_model_object = ModelObject::Create(path_name_real, res_name);
		if (mul_model_object.empty())
			return;

		//转换所有子模型
		for (ModelObject* model_object : mul_model_object)
		{
			//model_object -> model
			Model* model = g_vk->CreateModel(model_object);
			//记录model
			mul_model.push_back(model);
		}
		assert(!mul_model.empty());
		size_t id = _imp->_allMulModel.size();
		_imp->_mapName2Model[res_name] = id;
		_imp->_allMulModel.push_back(mul_model);

		//更新子模型
		size_t i = 0;
		for (ModelObject* model_object : mul_model_object)
		{//资源名+id
			//文件名
			std::string file_name = format("{}#{}", res_name, i);
			//model文件
			const std::string PATH_CACHE = GetPathBinary3D();
			std::string path_child = PATH_CACHE + file_name + ".model";
			if (model_object->IsHaveTexture())
			{//存在贴图则转存
				//tex文件路径
				std::string path_tex = PATH_CACHE + "texture/" + file_name + "/";
				File::CreateDirectory(path_tex);
				//复制贴图文件，并转换路径
model_object->ConvertTexturePath(path_tex);
			}
			model_object->SaveToFile(path_child);
			cache_node->_allSub.push_back(path_child);
			delete model_object;
			++i;
		}
	}
	FloatTime t1 = g_time->GetCurrent();
	log_msg("成功加载一个模型文件：{}，子模型数量：{}，从缓存：{}，耗时：{}",
		res_name, mul_model.size(), b_read_cache, t1 - t0);
}

gcActor Factory::CreateActor(std::string_view name)
{
	gcActor act = get_gc<Actor>();
	act->_idModel = _imp->_get_model_id(name);
	act->_trans = Transform::Create();
	act->_color = nullptr;
	act->_boneAnimation = _imp->_create_model_bone_animation(name);
	act->_rigidBody = nullptr;

	return act;
}


Camera* Factory::GetCamera()
{
	return g_vk->GetCamera();
}


gcSprite Factory::CreateSpriteDefault(const Color& col /*= ColorDef::WHITE*/)
{
	auto spr = get_gc<Sprite>();

	bool b_solid = col[3] == 0.0f || col[3] == 1.0f;
	//等于0时，用户很有可能随后修改透明度
	spr->_id = b_solid ? _imp->_idSolid : _imp->_idSolidTrans;
	spr->_quad = QUAD_DEFAULT_SPRITE;
	spr->_z = Z_DEFAULT;

	FactoryImp::SpriteInfo* spr_info = _imp->_get_sprite_info(spr->_id);
	assert(spr_info);

	for (int i = 0; i != 4; ++i)
	{
		spr->_col[i] = col;
		spr->_uv[i] = spr_info->_uv[i];
	}

	return spr;
}


gcSprite Factory::CreateSprite(const SpriteID& spr_id)
{
	FactoryImp::SpriteInfo* spr_info = _imp->_get_sprite_info(spr_id);
	if (!spr_info)
	{
		log_err("获取SpriteInfo失败：{}", to_string(spr_id));
		return g_factory->CreateSpriteDefault();
	}

	auto spr = get_gc<Sprite>();

	spr->SetColor(spr_info->_color);
	spr->_id = spr_id;
	spr->_quad = createQuad(Align::GetSize(spr_info->_rect), false)
		- toPosition(spr_info->_anchor);//偏移锚点
	spr->_z = Z_DEFAULT;
	for (int i = 0; i != 4; ++i)
		spr->_uv[i] = spr_info->_uv[i];

	return spr;
}


dnd::gcSprite Factory::CreateSprite(string_view name, size_t index /*= 0*/)
{
	auto iter = _imp->_mapName2SpriteID.find(string{ name });
	if (iter == _imp->_mapName2SpriteID.end())
	{
		debug_err(format("SpriteSheet不存在：{}", name));
		return g_factory->CreateSpriteDefault();
	}

	vector<SpriteID>& all_id = iter->second;

	if (index >= all_id.size())
	{
		debug_err(format("下标越界：{}，{}/{}，", name, index, all_id.size()));
		return g_factory->CreateSpriteDefault();
	}

	SpriteID& spr_id = all_id[index];
	return CreateSprite(spr_id);
}


vector<dnd::gcSprite> Factory::CreateSpriteMulti(string_view name, size_t num /*= 0*/, size_t index /*= 0*/)
{
	auto iter = _imp->_mapName2SpriteID.find(string{ name });
	if (iter == _imp->_mapName2SpriteID.end())
	{
		debug_err(format("SpriteSheet不存在：{}", name));
		return {};
	}

	vector<SpriteID>& all_id = iter->second;
	if (num == 0)
		num = all_id.size();

	vector<gcSprite> ret;
	ret.resize(num);
	for (size_t i = 0; i < num; ++i)
	{
		ret[i] = CreateSprite(all_id[i]);
	}
	return ret;
}



dnd::gcSprite Factory::CloneSprite(gcSprite& spr)
{
	auto ret = get_gc<Sprite>(*(spr.operator->()));
	//如果是拥有Coor，则需要深拷贝
	if (ret->_bOwnCoor)
		ret->_coor = spr->_coor->Clone();

	return ret;
}

dnd::Size Factory::GetSpriteTexSize(gcSprite& spr)
{
	SpriteID& spr_id = spr->_id;
	FactoryImp::SpriteInfo* spr_info = _imp->_get_sprite_info(spr_id);
	if (!spr_info)
	{
		debug_err("返回精灵信息失败！");
		return Math::CastU(SIZE_DEFAULT_SPRITE);
	}
	return Align::GetSize(spr_info->_rect);
}


size_t Factory::LoadFont(string_view path_name)
{
	return g_freetype->LoadFace(path_name);
}

size_t Factory::GetFontSize()
{
	return g_freetype->GetFontSize();
}


dnd::gcText Factory::CreateText(size_t font_id /*= 0*/,
	unsigned font_size, const Color& col,
	unsigned font_outline, const Color& col_outline,
	unsigned font_shadow, const Color& col_shadow)
{
	auto txt = get_gc<Text>();

	if (font_id >= g_freetype->GetFontSize())
	{
		debug_err("字体id越界，将使用0号！");
		dnd_assert(font_id);
		font_id = 0;
	}

	txt->_fontId = font_id;
	txt->_fontSize[TextParam::NORMAL] = font_size;
	txt->_fontSize[TextParam::OUTLINE] = font_outline;
	txt->_fontSize[TextParam::SHADOW] = font_shadow;
	txt->_col[TextParam::NORMAL] = col;
	txt->_col[TextParam::OUTLINE] = col_outline;
	txt->_col[TextParam::SHADOW] = col_shadow;
	txt->_coor = Coor::Create();

	return txt;
}


CharImage* Factory::GetChar(const CharInfo& info)
{//缓存工作由CreateSpriteChar完成
	return g_freetype->GetChar(info);
}

float Factory::CreateSpriteChar(const CharInfo& info, gcSprite& spr, gcSprite& spr_outline)
{
	auto fn_failed = [&]()
	{
		spr = CreateSpriteDefault();
		spr->SetQuad(createQuad(info._size, false));

		spr_outline = CreateSpriteDefault();
		spr_outline->SetQuad(createQuad(info._size, false));
	};

	if (info._font >= g_freetype->GetFontSize())
	{
		fn_failed();
		return 0;
	}

	if (info._size == 0)
	{
		debug_err("字体大小不能为0！");
		fn_failed();
		return 0;
	}

	FactoryImp::CharSprite& char_spr = _imp->_hashCharImage[info];
	if (char_spr._data[0]._idTex == 0)
	{//还没有注册
		CharImage* char_img = g_freetype->GetChar(info);
		if (char_img == nullptr)
		{
			debug_err("GetChar失败！");
			fn_failed();
			return 0;
		}

		char_spr._advance = char_img->_advance;
		char_spr._anchor = { -char_img->_bearingX, char_img->_bearingY };

		//0
		if (!_imp->_reg_image(char_img->_image, char_spr._data[0]._idTex, char_spr._data[0]._rect))
		{
			delete char_img;
			debug_err("注册图像失败！");
			fn_failed();
			return 0;
		}
		_imp->_rect_to_uv(char_spr._data[0]._rect, char_spr._data[0]._uv);

		//1
		if (info._outline > 0)
		{
			if (!_imp->_reg_image(char_img->_imageOutline, char_spr._data[1]._idTex, char_spr._data[1]._rect))
			{
				delete char_img;
				debug_err("注册图像（描边）失败！");
				fn_failed();
				return 0;
			}
			_imp->_rect_to_uv(char_spr._data[1]._rect, char_spr._data[1]._uv);
		}

		delete char_img;
	}

	//0
	spr = MemoryPool::GetGC<Sprite>();

	spr->SetColor(ColorDef::WHITE);
	spr->_id = { char_spr._data[0]._idTex, (size_t)-1};
	spr->_quad = createQuad(Align::GetSize(char_spr._data[0]._rect), false)
		- char_spr._anchor;//偏移锚点
	spr->_z = Z_DEFAULT;
	for (int i = 0; i != 4; ++i)
		spr->_uv[i] = char_spr._data[0]._uv[i];

	//1
	if (info._outline > 0)
	{
		spr_outline = MemoryPool::GetGC<Sprite>();

		spr_outline->SetColor(ColorDef::WHITE);
		spr_outline->_id = { char_spr._data[1]._idTex, (size_t)-1 };
		spr_outline->_quad = createQuad(Align::GetSize(char_spr._data[1]._rect), false)
			- char_spr._anchor;//偏移锚点
		spr_outline->_z = Z_DEFAULT;
		for (int i = 0; i != 4; ++i)
			spr_outline->_uv[i] = char_spr._data[1]._uv[i];
	}

	return char_spr._advance;
}

void Factory::AddColor(string_view name, const Color& col)
{
	_hashTagColor[string{ name }] = col;
}


dnd::Color Factory::GetColor(string_view name)
{
	if (name.size() == 10
		&& name[0] == '0'
		&& name[1] == 'x')
	{//尝试十六进制
		return createColor(name);
	}

	auto iter = _hashTagColor.find(string{ name });
	if (iter == _hashTagColor.end())
	{
		debug_err("Tag颜色查找失败：" + string{name});
		return ColorDef::WHITE;
	}
	else
		return iter->second;
}

std::optional<dnd::Color> Factory::GetColorCheck(string_view name)
{
	auto iter = _hashTagColor.find(string{ name });
	if (iter == _hashTagColor.end())
	{
		return std::nullopt;
	}
	else
		return iter->second;
}


void Factory::ExportTexture2D()
{
	for(size_t i = 0; i < g_vk->GetCanvasSize(); ++i)
	{
		VK::Canvas* canvas = g_vk->GetCanvas(i);
		string str = format("{}{}.png", _strPathTemp, i);
		g_vk->ExportTexture(canvas->_texture, str);
	}
}


struct ColorTag
{
	char _name[32];
	uint32_t _color;
};

void Factory::LoadColorCsv(string_view name)
{
	vector<ColorTag> all;
	CsvFile::Deserialize(name, all);

	for (auto& iter : all)
	{
		AddColor(iter._name, ABGR::CreateColor(iter._color));
	}
}


void Factory::DeleteBinary(bool b_all, bool b_2d, bool b_3d)
{
	if (!_bSetPath)
	{
		log_err0("尚未指定输出目录！");
		return;
	}
	if (b_all)
		File::DeleteContent(GetPathBinary());
	else
	{
		if (b_2d)
			File::DeleteContent(GetPathBinary2D());
		if (b_3d)
			File::DeleteContent(GetPathBinary3D());
	}
}

constexpr string_view NAME_CACHE_MODEL = "model.cache";

void Factory::_init_path()
{
	if (!_bSetPath)
	{
		_strPathBinary = "binary/";
		_bSetPath = true;
	}

	g_file->CreateDirectory(GetPathTemp());
	g_file->CreateDirectory(GetPathBinary3D());

	//因为每个模型单独存放，不会合并，所以算法不一样
	//针对每一个模型文件，缓存 效验值、中间文件路径
	//如果效验值不同，则生成中间文件，并更新效验值
	_imp->_modelCache.Load(GetPathBinary3D() + string{ NAME_CACHE_MODEL });

	//合并大图纹理，生成Canvas
	_load_sprite();
}

void Factory::_init_defualt_res()
{
	//先使用一下，保证gcSprite后于gcText析构
	gcSprite spr = CreateSpriteDefault();
	spr->SetColor(ColorDef::RED);


	//默认颜色
	AddColor("red", ColorDef::RED);
	AddColor("green", ColorDef::GREEN);
	AddColor("blue", ColorDef::BLUE);
	AddColor("white", ColorDef::WHITE);
	AddColor("black", ColorDef::BLACK);
	AddColor("yellow", ColorDef::YELLOW);
	AddColor("purple", ColorDef::PURPLE);
	AddColor("cyan", ColorDef::CYAN);

	//默认字体
	LoadFont("dnd/defualt_font");

	//-------------默认模型-------------------
	//加载model_object
	ModelObject* model_object = new ModelObject;
	model_object->Load("dnd/defualt_model");
	//model_object -> model
	Model* model = g_vk->CreateModel(model_object);
	delete model_object;
	dnd_assert(model);

	size_t id = _imp->_allMulModel.size();
	_imp->_mapName2Model[":"] = id;
	_imp->_allMulModel.push_back({ model });
}


void FactoryImp::_rect_to_uv(const RectU& rect, Vector2* uv)
{
	using namespace Align;
	Vector4 ltrb;
	for (int i = 0; i != 4; ++i)
		ltrb[i] = rect[i] / (real)SIZE_TEXTURE_2D;

	uv[(size_t)Corner::LT] = GetLT(ltrb);
	uv[(size_t)Corner::RT] = GetRT(ltrb);
	uv[(size_t)Corner::LB] = GetLB(ltrb);
	uv[(size_t)Corner::RB] = GetRB(ltrb);

	/*for (int i = 0; i != 4; ++i)
		uv[i][1] = 1.0f - uv[i][1];*/
}

constexpr uint32_t VERSION = 1;
void FactoryImp::_save_sprite_info(string_view path_name)
{
	StreamOutput s;

	s.Write(&VERSION);

	s.Write(&_idTrans);
	s.Write(&_idSolid);
	s.Write(&_idSolidTrans);

	s.Write(&_allSpriteInfo);
	s.Write(&_mapName2SpriteID);

	s.Save(path_name);
}


bool FactoryImp::_load_sprite_info(string_view path_name)
{
	StreamInput s;
	if (!s.LoadFromFile(path_name))
		return false;

	uint32_t version;
	s.Read(&version);
	if (version != VERSION)
		return false;

	s.Read(&_idTrans);
	s.Read(&_idSolid);
	s.Read(&_idSolidTrans);

	s.Read(&_allSpriteInfo);
	s.Read(&_mapName2SpriteID);

	return true;
}

dnd::BoneAnimation* FactoryImp::_create_model_bone_animation(string_view name)
{
	auto iter = _mapName2Model.find(string{ name });
	if (iter == _mapName2Model.end())
	{
		debug_err("未知模型名称: " + string{ name });
		return 0;
	}
	//现在只有一个model
	vector<Model*> mul_model = _allMulModel[iter->second];
	dnd_assert(mul_model.size() == 1);
	Model* model = mul_model[0];
	if (!model->_boneData)
		return nullptr;
	BoneData* bone_data = model->_boneData;
	//存在骨骼动画，则生成实例
	if (bone_data->_allAnimation.empty())
	{
		debug_warn(format("模型没有任何动画，但存在骨骼绑定：{}", name));
		return nullptr;
	}
	BoneAnimation* ret = new BoneAnimation;
	ret->_skinndeData = bone_data;
	ret->_finalTrans.resize(bone_data->GetBoneSize());
	ret->_clipName = bone_data->_allAnimation.begin()->first;
	ret->_id = g_vk->GetUboBoneFree();
	if (ret->_id == -1)
	{
		return nullptr;
	}
	g_vk->SetUboBoneUse(ret->_id);
	return ret;
}

bool FactoryImp::_reg_image(Image* image, size_t& id_tex, RectU& rect)
{
	bool b_add = false;
	for (size_t i = 0; i < _allTexPack.size(); ++i)
	{
		if (_allTexPack[i].Add(image->GetSize(), rect))
		{
			b_add = true;
			id_tex = _numTexStatic + i;
			break;
		}
	}

	if (!b_add)
	{//分配一个新的
		TexPack tex_pack;
		tex_pack.Reset({ SIZE_TEXTURE_2D, SIZE_TEXTURE_2D });
		if (!tex_pack.Add(image->GetSize(), rect))
		{
			debug_err("注册图像失败！可能是图像太大。需要小于SIZE_TEXTURE_2D。");
			return false;
		}
		id_tex = _numTexStatic + _allTexPack.size();
		_allTexPack.emplace_back(tex_pack);

		Image* image_big = Image::Create(SIZE_TEXTURE_2D_SIZE, ColorDef::BLUE);
		g_vk->CreateCanvas(id_tex, image_big);
		delete image_big;
	}
	
	Texture tex = g_vk->GetCanvas(id_tex)->_texture;

	g_vk->UpdateTexture2D(tex, Align::GetLT(rect),
		image, createRectU(image->GetSize()));

	return true;
}


void Factory::_save_cache()
{
	_imp->_modelCache.Save(GetPathBinary3D() + string{ NAME_CACHE_MODEL });
}

void Factory::_load_sprite()
{
	dnd_assert(_bSetPath);
	//cache目录创建
	const string PATH_CACHE = GetPathBinary2D();
	g_file->CreateDirectory(PATH_CACHE);


	//如果文件没有修改，则尝试从out目录加载纹理
	if (!g_file->CheckPathFileModified(_strPathImage, PATH_CACHE + "file.cache", true))
	{
		if (_imp->_load_sprite_info(PATH_CACHE + "sprite.cache"))
		{//加载成功，才不进行后面的注册操作
			size_t tex_size = _imp->_allSpriteInfo.size();

			for (size_t i = 0; i != tex_size; ++i)
			{
				string tex_path = PATH_CACHE + to_string(i) + ".png";
				Image* image_big = Image::Create(tex_path);
				if (image_big == nullptr)
				{
					debug_err("纹理加载失败：" + tex_path);
					continue;
				}
				//创建纹理资源（创建Canvas，并创建纹理）
				g_vk->CreateCanvas(i, image_big);
				delete image_big;
			}
			debug_msg("从缓存目录读取2d资源完成：" + PATH_CACHE);
			_imp->_numTexStatic = tex_size;//记录2d静态纹理数量
			return;
		}
	}

	//遍历所有图像
	vector<string> mul_file;
	g_file->GetPathFileAll(_strPathImage, mul_file, ".(png|jpg|jpeg|bmp)$");

	list<FactoryImp::SheetNode> list_sheet_node_normal;
	list<FactoryImp::SheetNode> list_sheet_node_trans;

	for (string& path_name : mul_file)
	{
		debug(format("开始加载文件：{}", path_name));
		//0.image
		Image* image = Image::Create(path_name);
		if (!image)
			continue;
		//1.meta
		string meta_name = path_name;
		String::ReplaceExtension(meta_name, "json");

		struct ParamSheet
		{
			struct Node
			{
				string _anchor;
				string _color;
			};

			Size _split;
			string _anchor;//公共锚点
			unordered_map<size_t, Node> _allSprite;//精灵单独配置
			ParamSheet() :
				_split{ 1, 1 },
				_anchor{}
			{}
		};
		ParamSheet _paramSheet;

		ifstream ifs;
		if (g_file->GetFile(meta_name, ifs))
		{
			json j = json::parse(ifs);
			json_get(j, "split", _paramSheet._split);//分割
			json_get(j, "anchor", _paramSheet._anchor);//锚点
			//子元素信息
			for (unsigned y = 0; y < _paramSheet._split[1]; ++y)
				for (unsigned x = 0; x < _paramSheet._split[0]; ++x)
				{
					size_t index = (size_t)(y * _paramSheet._split[0] + x);
					ParamSheet::Node node;
					json j_spr;
					json_get(j, "sprite_" + to_string(index), j_spr);//独立信息
					if (j_spr.empty())
						continue;
					json_get(j_spr, "anchor", _paramSheet._allSprite[index]._anchor);//锚点
					json_get(j_spr, "color", _paramSheet._allSprite[index]._color);//颜色
				}
		}
		Size wh = image->GetSize() / _paramSheet._split;//单图大小
		Point anchor_pub = Align::Anchor2Point(wh, _paramSheet._anchor);//公用锚点

		//2.record
		unsigned index = 0;
		for (unsigned y = 0; y < _paramSheet._split[1]; ++y)
		{
			for (unsigned x = 0; x < _paramSheet._split[0]; ++x)
			{
				FactoryImp::SheetNode img_rect;
				img_rect._pathName = path_name;
				img_rect._rect = createRectU(PointU{ x * wh[0], y * wh[1] }, wh);
				img_rect._index = index;

				//如果自己有专门配置的锚点，则优先使用
				auto iter = _paramSheet._allSprite.find(index);
				if (iter == _paramSheet._allSprite.end())
				{
					img_rect._anchor = anchor_pub;
				}
				else
				{
					ParamSheet::Node& node = iter->second;
					img_rect._anchor = Align::Anchor2Point(wh, node._anchor);
				}

				PointU lt = Align::GetLT(img_rect._rect);
				//去透明空白部分
				image->CalcLeastRect(img_rect._rect);
				//更新锚点
				img_rect._anchor -= toPoint(Align::GetLT(img_rect._rect) - lt);
				//是否含有半透明颜色
				bool is_have_translucent = image->IsHaveTranslucent(img_rect._rect);
				if (is_have_translucent)
					list_sheet_node_trans.push_back(img_rect);
				else
					list_sheet_node_normal.push_back(img_rect);

				//即使空白，还是要自增下标
				++index;
			}
		}
		delete image;
	}
	//特殊精灵
	list_sheet_node_normal.push_back({ ":", 0, createRectU(SIZE_SPRITE_DEFAULT), {} });
	list_sheet_node_trans.push_back({ ":", 0, createRectU(SIZE_SPRITE_DEFAULT), {} });

	//3.合并图集
	TexturePack::Static pack;
	pack.SetSize(SIZE_TEXTURE_2D_SIZE);
	size_t pack_id = 0;//当前操作图集id

	//tex id -> nrit
	vector<list<FactoryImp::SheetNodeTarget>> all_snt;

	//获得大小
	auto fn_get_size = [](const FactoryImp::SheetNode& nri) {
		return Align::GetSize(nri._rect);
	};
	//成功加入操作
	auto fn_call_back = [&](const FactoryImp::SheetNode& nri, const PointU& lt) {
		all_snt[pack_id].push_back({nri, lt});
	};
	//直到全部添加
	while (!list_sheet_node_normal.empty())
	{
		all_snt.push_back({});
		pack.Calc(list_sheet_node_normal, fn_get_size, fn_call_back);
		++pack_id;
	}
	//记录id
	_imp->_idTrans[0] = pack_id;
	_imp->_idTrans[1] = 0;//all_snt.back().size()
	//直到全部添加
	while (!list_sheet_node_trans.empty())
	{
		all_snt.push_back({});
		pack.Calc(list_sheet_node_trans, fn_get_size, fn_call_back);
		++pack_id;
	}
	//4.创建纹理
	size_t id_tex = 0; 
	size_t index_special = 0;//特殊精灵标记
	for (auto& iter : all_snt)
	{
		//整个大图
		Image* image_big = Image::Create(SIZE_TEXTURE_2D_SIZE, ColorDef::PURPLE);
		size_t id_rect = 0;
		for (FactoryImp::SheetNodeTarget& snt : iter)
		{
			Image* image = nullptr;
			bool b_reg_special = false;//是否以特殊精灵创建
			if (snt._sheetNode._pathName == ":")
			{//纯色精灵
				image = Image::Create(SIZE_SPRITE_DEFAULT, ColorDef::WHITE);
				b_reg_special = true;
				if (index_special == 0)
				{//第一个为不透明纯色
					_imp->_idSolid = { id_tex, id_rect };
				}
				else if (index_special == 1)
				{//第二个为透明纯色
					_imp->_idSolidTrans = { id_tex, id_rect };
				}
				++index_special;
			}
			else
			{
				image = Image::Create(snt._sheetNode._pathName);
			}
			dnd_assert(image);
			//加入到大图
			image_big->AddImageRect(image, snt._sheetNode._rect, snt._lt);
			//--------------------记录Rect到Factory的_vecRectInfo----------------
			//名字转换
			string name;
			if (!b_reg_special)
			{//不是默认纯色精灵才变
				name = String::GetResName(_strPathImage, snt._sheetNode._pathName);
			}
			else
				name = snt._sheetNode._pathName;

			//取得图像named的 所有SpriteID
			//同一图像的子图像会注册到同一SpriteID列表，但是由于注册顺序的不同，需要按拆分时的编号写入
			vector<SpriteID>& vec_spr_id = _imp->_mapName2SpriteID[string{ name }];
			SpriteID& spr_id = Pick::CreateIfEmpty(vec_spr_id, size_t(snt._sheetNode._index));
			spr_id[0] = id_tex;
			spr_id[1] = id_rect;

			//{纹理id，区域id} -> { SpriteInfo }
			FactoryImp::SpriteInfo& info = Pick::CreateIfEmpty(
				_imp->_allSpriteInfo, id_tex, id_rect);

			info._rect = createRectU(snt._lt, Align::GetSize(snt._sheetNode._rect));
			_imp->_rect_to_uv(info._rect, info._uv);
			info._anchor = snt._sheetNode._anchor;
			info._color = ColorDef::WHITE;

			delete image;
			++id_rect;
		}
		image_big->SaveToFile(PATH_CACHE + to_string(id_tex) + ".png");
		//创建vk资源
		g_vk->CreateCanvas(id_tex, image_big);
		delete image_big;
		++id_tex;
	}
	_imp->_save_sprite_info(PATH_CACHE + "sprite.cache");
	debug_msg(format("读取2d资源从：{}，并生成到：{}", _strPathImage, PATH_CACHE));
	_imp->_numTexStatic = id_tex;//记录2d静态纹理数量
}
Factory::Factory():
	_bSetPath{false},
	_idTemp{0}
{
	_imp = new FactoryImp;
}

Factory::~Factory()
{
	for (auto& iter : _imp->_allMulModel)
	{
		for (Model* model : iter)
		{
			g_vk->DeleteModel(model);
		}
	}
	_save_cache();
	delete _imp;
}

}