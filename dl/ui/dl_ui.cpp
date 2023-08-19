#include "ui/dl_ui.h"

#include "io/dl_file.h"

namespace dl::UI
{

void Panel::Add(Components* cpts)
{
	//ElementData组件处理
	Cpt::ElementData* ele_data = cpts->Get<Cpt::ElementData>();

	Position offset{};
	if (ele_data)
	{//计算offset
		offset = ele_data->GetOffset();
	}

	//组件处理
	for (AnyType& iter : cpts->GetVectorAny())
	{
		if (auto cpt = iter.Cast<Cpt::GetCoor>())
		{
			Coor* coor = cpt->Call();
			coor->SetParent(_coor);
			if (ele_data)
			{
				coor->SetPosition(_locator.Get(
					Math::CastU(ele_data->_size), offset));
			}
			else
			{
				log_warn0("TODO：暂未处理没有ele_data情况！");
			}

			//if (_bDisableLocator)//禁用定位器，允许用户手动设置位置
			//	coor->DtPosition(offset);
			//else
			//	coor->SetPosition(_locator.Get() + offset);
		}
		else if (auto cpt = iter.Cast<Cpt::SetOrder>())
		{
			cpt->Call(_order);
		}
		else if (auto cpt = iter.Cast<Panel*>())
		{
			*cpt = this;
		}
	}


	//元素是 spr
	/*if (auto cpt = cpts->Cast<Sprite>())
	{
		_add_sprite(cpt);
	}*/



	_ele.push_back(cpts);
}

void Panel::Add(std::string_view json_path)
{
	std::ifstream ifs = File::Get(json_path);
	if (!ifs.is_open())
	{
		log_err("json文件并不存在：{}", json_path);
		return;
	}
	json j = json::parse(ifs);
	for (auto& iter : j)
	{
		std::string type;
		std::string str;
		Json::Get(iter, "type", type);
		Json::Get(iter, "string", str);
		//解析type
		std::vector<std::string> vec_type = String::Split(type, '.');
		if (vec_type.size() != 2)
		{
			log_err0("元素的type应该有两个字段！");
			continue;
		}
		ElementType ele_type = String2ElementType(vec_type[0]);
		if (ele_type == ElementType::UNKNOWN)
			continue;
		if (ele_type == ElementType::BUTTON)
		{
			ButtonSprite* btn = g_ui->CreateButtonSprite(vec_type[1]);
			btn->SetString(lang(str));
			Add(btn->GetCpt());
		}

		//debug(type + str);
	}
}

void Panel::Update()
{
	_bUpdate = true;
	if (_bNeedRefreshPos)
	{
		_bNeedRefreshPos = false;

		_refresh_pos((*_node->_parent)->GetSize());
	}
	for (Components* comps : _ele)
	{
		Cpt::Update* cpt = comps->Get<Cpt::Update>();
		if(!cpt)
			continue;
		cpt->Call();

		//如果自己是radio且打开，则将其它radio变为非open
		if (UI::ButtonBase* c = comps->Cast<UI::ButtonBase>())
		{
			if (c->GetMode() == UI::ButtonBase::Mode::RADIO
				&& c->IsOpen())
			{
				for (Components* comps1 : _ele)
				{
					if (comps1 != comps)
					{
						UI::ButtonBase* c1 = comps1->Cast<UI::ButtonBase>();
						if (c1 && c1->GetMode() == UI::ButtonBase::Mode::RADIO)
						{
							c1->SetOpen(false);
						}
					}
				}
			}
		}
	}
}

void Panel::Render()
{
	_bRender = true;
	/*if (_bg)
		{
			_bg->_spr->Render();
		}*/

	for (Components* comps : _ele)
	{
		Cpt::Render* cpt = comps->Get<Cpt::Render>();
		if (!cpt)
			continue;
		cpt->Call();
	}
}

void Panel::_refresh_pos(const Size& size)
{
	_coor->SetPosition(_posPixel + _posScale * toPosition(size));
}

UI::Text* Manager::CreateText(std::string_view name)
{
	auto iter = _allText.find(std::string{ name });
	if (iter == _allText.end())
	{
		log_err("UI::Text不存在，请使用Register注册：{}", name);
		return UI::Text::Create(g_factory->CreateTextDefault());
	}
	return iter->second->Clone();
}


gcText Manager::CreateTextOnly(std::string_view name)
{
	auto iter = _allText.find(std::string{ name });
	if (iter == _allText.end())
	{
		log_err("UI::Text不存在，请使用Register注册：{}", name);
		return g_factory->CreateTextDefault();
	}
	return g_factory->CloneText(iter->second->GetText());
}


MsgBox* Manager::CreateMsgBox(std::string_view name)
{
	auto iter = _allMsgBox.find(std::string{ name });
	if (iter == _allMsgBox.end())
	{
		log_err("MsgBox不存在，请使用Register注册：{}", name);
		return CreateMsgBoxDefault();
	}
	return iter->second->Clone();
}

UI::ButtonSprite* Manager::CreateButtonSprite(std::string_view name)
{
	auto iter = _allBtnSprite.find(std::string{ name });
	if (iter == _allBtnSprite.end())
	{
		log_err("ButtonSprite不存在，请使用Register注册：{}", name);
		return CreateButtonSpriteDefault();
	}
	return iter->second->Clone();
}

Background* Manager::CreateBackground(std::string_view name)
{
	auto iter = _allBackground.find(std::string{ name });
	if (iter == _allBackground.end())
	{
		log_err("Background不存在，请使用Register注册：{}", name);
		return CreateBackgroundDefault();
	}
	return iter->second->Clone();
}

MsgBox* Manager::CreateMsgBoxDefault()
{
	Background* bg = CreateBackgroundDefault();
	bg->SetExtra({ 32,32 });
	bg->SetOffset({ -16, -16 });
	ButtonSprite* btn = CreateButtonSpriteDefault(ButtonStyle::NORMAL);
	ButtonSprite* btn_close = CreateButtonSpriteDefault(ButtonStyle::CLOSE);

	MsgBox* ret = MsgBox::Create(
		bg,
		g_factory->CreateTextDefault(),
		g_factory->CreateTextDefault(),
		btn, btn_close, 32.0f
	);
	return ret;
}

UI::ButtonSprite* Manager::CreateButtonSpriteDefault(ButtonStyle style)
{
	//34/55 约等于 0.618
	Position size{ 32, 32 };
	switch (style)
	{
	case ButtonStyle::SMALL:
		size = { 28, 17 };
		break;
	case ButtonStyle::NORMAL:
		size = { 55, 34 };
		break;
	case ButtonStyle::LARGE:
		size = { 110, 78 };
		break;
	case ButtonStyle::CLOSE:
		size = { 24, 24 };
		break;
	}

	std::vector<gcSprite> mul_spr;
	mul_spr.resize(3);
	for (size_t i = 0; i < 3; ++i)
	{
		mul_spr[i] = g_factory->CreateSpriteDefault();
		mul_spr[i]->SetQuad(createQuad(size, true));
	}
	mul_spr[0]->SetColor(ColorDef::WHITE);
	mul_spr[1]->SetColor(ColorDef::GREEN);
	mul_spr[2]->SetColor(ColorDef::BLUE);
	ButtonSprite* ret = ButtonSprite::Create(mul_spr);
	return ret;
}

Background* Manager::CreateBackgroundDefault()
{
	Background* ret = Background::Create();
	gcSprite spr = g_factory->CreateSpriteDefault();
	spr->SetColor(ColorDef::GRAY);
	ret->Set(spr);
	return ret;
}

void Manager::Register(std::string_view json_path)
{
	std::ifstream ifs = File::Get(json_path);
	if (!ifs.is_open())
	{
		log_err("json文件并不存在：{}", json_path);
		return;
	}
	json j = json::parse(ifs);
	RegKey key;

	//类型名字检查
	std::string type;
	Json::Get(j, "type", type);
	if (type.empty())
	{
		log_err0("必须含有type字段！例如text");
		return;
	}
	Json::Get(j, "name", key._name);
	if (key._name.empty())
	{
		log_err0("必须含有name字段！例如normal");
		return;
	}
	key._type = String2ElementType(type);
	if (key._type == ElementType::UNKNOWN)
		return;

	key._json = std::string{ json_path };
	_allReg.push_back(key);
}

void Manager::_reg_background(json& j, const std::string& name)
{
	if (_allBackground.contains(name))
	{
		log_err("name错误（不能为空，或重复）：{}", name);
		return;
	}
	Background* bg = nullptr;
	std::string spr;
	std::string spr9;
	Json::Get(j, "spr", spr);
	Json::Get(j, "spr9", spr9);

	if (!spr.empty())
	{
		gcSprite p_spr = g_factory->CreateSprite(spr);
		bg = Background::Create();
		bg->Set(p_spr);
	}
	else if (!spr9.empty())
	{
		Sprite9* p_spr9 = Sprite9::Create(spr9);
		bg = Background::Create();
		bg->Set(p_spr9);
	}

	if (bg)
	{
		Point extra;
		if (Json::Get(j, "extra", extra))
			bg->SetExtra(extra);
		Point offset;
		if (Json::Get(j, "offset", offset))
			bg->SetOffset(offset);

		_allBackground[name] = bg;
		log_msg("成功注册一个Background：{}", name);
	}
	else
	{
		log_msg("没有有效的字段：{}（spr、spr9）", name);
	}
}

void Manager::_reg_text(json& j, const std::string& name)
{
	if (_allText.contains(name))
	{
		log_err("name错误（不能为空，或重复）：{}", name);
		return;
	}

	std::string color;
	std::string color_o;
	std::string color_s;
	std::string anchor;
	size_t id;
	unsigned size;
	std::string str;
	std::optional<Color> opt_color;
	std::optional<Color> opt_color_o;
	std::optional<Color> opt_color_s;
	Align::Direction2 hv;

	//id、大小、颜色
	Json::Get(j, "id", id);
	if (id >= g_factory->GetFontSize())
	{
		log_err("id越界：{}", id);
		return;
	}
	Json::Get(j, "size", size);
	Json::Get(j, "string", str);

	//颜色
	if (Json::Get(j, "color", color))
		opt_color = g_factory->GetColor(color);
	if (Json::Get(j, "color_o", color_o))
		opt_color_o = g_factory->GetColor(color_o);
	if (Json::Get(j, "color_s", color_s))
		opt_color_s = g_factory->GetColor(color_s);

	//对齐
	if (Json::Get(j, "anchor", anchor))
	{
		hv = Align::Anchor2Direction(anchor);
	}

	gcText txt = g_factory->CreateText(id, size);
	if (opt_color.has_value())
		txt->SetColor(opt_color.value());
	if (opt_color_o.has_value())
		txt->SetColor(opt_color_o.value(), TextParam::OUTLINE);
	if (opt_color_s.has_value())
		txt->SetColor(opt_color_s.value(), TextParam::SHADOW);

	txt->SetString(str);
	UI::Text* ret = UI::Text::Create(txt);
	ret->SetElementData(hv);

	_allText[name] = ret;
	log_msg("成功注册一个Text：{}", name);
}

void Manager::_reg_button(json& j, const std::string& name)
{
	if (_allBtnSprite.contains(name))
	{
		log_err("name错误（不能为空，或重复）：{}", name);
		return;
	}

	std::string style;
	std::string mode;
	std::string spr;
	std::string txt;

	Json::Get(j, "style", style);
	Json::Get(j, "mode", mode);
	Json::Get(j, "spr", spr);
	Json::Get(j, "txt", txt);

	if (style == "sprite")
	{
		std::vector<gcSprite> mul_spr = g_factory->CreateSpriteMulti(spr);
		ButtonSprite* btn = ButtonSprite::Create(mul_spr);
		if (!txt.empty())
		{
			gcText p_txt = CreateTextOnly(txt);
			btn->AddText(p_txt, {}, {});
		}
		//mode
		if (mode == "switch")
			btn->SetMode(UI::ButtonBase::Mode::SWITCH);
		else if (mode == "radio")
			btn->SetMode(UI::ButtonBase::Mode::RADIO);

		_allBtnSprite[name] = btn;
		log_msg("成功注册一个ButtonSprite：{}", name);
	}
	else
	{
		log_msg("style未知：{}", style);
		return;
	}

}

void Manager::_reg_msg_box(json& j, const std::string& name)
{
	if (_allMsgBox.contains(name))
	{
		log_err("name错误（不能为空，或重复）：{}", name);
		return;
	}

	std::string bg;
	std::string txtTitle;
	std::string txt;
	std::string btn;
	std::string btnClose;
	Float dxBtn;

	Json::Get(j, "bg", bg);
	Json::Get(j, "txt_title", txtTitle);
	Json::Get(j, "txt", txt);
	Json::Get(j, "btn", btn);
	Json::Get(j, "btn_close", btnClose);
	Json::Get(j, "dx_btn", dxBtn);

	Background* p_bg = CreateBackground(bg);
	MsgBox* msg_box = MsgBox::Create(
		p_bg,
		CreateTextOnly(txtTitle),
		CreateTextOnly(txt),
		CreateButtonSprite(btn),
		CreateButtonSprite(btnClose),
		dxBtn);

	_allMsgBox[name] = msg_box;
	log_msg("成功注册一个MsgBox：{}", name);
}

void Manager::RegisterEnd()
{
	_allReg.sort();

	for (RegKey& key : _allReg)
	{
		std::ifstream ifs = File::Get(key._json);
		if (!ifs.is_open())
		{
			log_err("json文件并不存在：{}", key._json);
			return;
		}
		json j = json::parse(ifs);

		switch (key._type)
		{
		case ElementType::BACKGROUND:
			_reg_background(j, key._name);
			break;
		case ElementType::TEXT:
			_reg_text(j, key._name);
			break;
		case ElementType::BUTTON:
			_reg_button(j, key._name);
			break;
		case ElementType::MSG_BOX:
			_reg_msg_box(j, key._name);
			break;
		default:
			assert(0);
			break;
		}
	}
}

void Manager::RegisterAll(std::string_view path)
{
	std::vector<std::string> all_file;
	File::GetPathFileAll(path, all_file, ".json");
	for (auto& iter : all_file)
	{
		Register(iter);
	}
	RegisterEnd();
}

}



