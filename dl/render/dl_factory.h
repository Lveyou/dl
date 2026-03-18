/**
* @file		dl_factory.h
* @brief	资源工厂
*
*
* @version	1.1
* @author	lveyou
* @date		21-08-06
*
* @note		精灵是不具名的，存在于精灵表的序列之中。而精灵表具名。
* @note		默认精灵与默认演员的隐含名字为“:”。
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include <unordered_map>
#include <optional>

#include "dl_type.h"
#include "base/dl_color.h"
#include "io/dl_log.h"
#include "io/dl_file.h"
#include "render/dl_sprite.h"
#include "render/dl_actor.h"
#include "render/dl_font.h"
#include "render/dl_text.h"
#include "render/dl_animation_info.h"
#include "render/dl_animation.h"

namespace dl
{

constexpr Size SIZE_SPRITE_DEFAULT = { 32, 32 };
constexpr std::string_view STR_PATH_2D = "2d/";
constexpr std::string_view STR_PATH_3D = "3d/";

class FactoryImp;
class Camera;
//! 资源工厂，加载、管理、创建各种资源
class Factory
{
	friend class System;
	friend class Engine;
public:
	/**
	* @brief 设置 各种路径
	* @note	请在System::Start之前设置。如果不调用，会使用默认值
	*/
	void SetPath(
		std::string_view path_image = "image/",
		std::string_view path_model = "model/",
		std::string_view path_binary = "binary/",
		std::string_view path_temp = "temp/")
	{ 
		if (_bSetPath)
		{
			log_damage0("只能设置一次，在调用Start之前！");
			return;
		}
		_bSetPath = true;
		_mapPathImage[""] = path_image;
		_strPathModel = path_model;
		_strPathBinary = path_binary;
		_strPathTemp = path_temp;
	}
	/**
	* @brief 设置发布模式，使用binary资源
	*/
	void SetReleaseMode()
	{
		_bUseBinary = true;
	}
	/**
	* @brief 注册图像加载路径
	* @param[in] path_name 路径
	* @param[in] name 路径别名
	*/
	void RegisterImagePath(std::string_view path, std::string_view name)
	{
		if (_bSetPath)
		{
			log_err("请在调用SetPath之前添加图像路径：{}，{}", path, name);
			return;
		}
		auto iter = _mapPathImage.find(name);
		if (iter != _mapPathImage.end())
		{
			log_err("重复添加图像路径：{}，{}", path, name);
			return;
		}
		_mapPathImage[std::string{ name }] = path;
	}
	/**
	* @brief 加载模型文件
	* @param[in] path_name 绝对路径 或 资源路径
	* @param[in] name 自定义名称
	*/
	void LoadModel(std::string_view path_name, std::string_view name = "");

	/**
	* @brief 返回图像目录
	*/
	std::string GetPathImage()
	{
		return _mapPathImage[""];
	}
	/**
	* @brief 返回音效目录
	*/
	std::string GetPathVoice()
	{
		return _strPathVoice;
	}
	
	/**
	* @brief 返回资源缓存目录，例如"binary/"
	*/
	std::string GetPathBinary()
	{
		return _strPathBinary;
	}
	/**
	* @brief 返回3d资源缓存目录，例如"binary/3d/"
	*/
	std::string GetPathBinary3D()
	{
		return _strPathBinary + std::string{ STR_PATH_3D };
	}
	/**
	* @brief 返回2d资源缓存目录，例如"binary/2d/"
	*/
	std::string GetPathBinary2D()
	{
		return _strPathBinary + std::string{ STR_PATH_2D };
	}
	/**
	* @brief 返回临时文件路径，例如"temp/"
	*/
	std::string GetPathTemp()
	{
		return _strPathTemp;
	}
	/**
	* @brief 返回临时文件名，例如"temp/1"
	* @param[in] str_fmt 存在时添加后缀（额外添加.）
	*/
	std::string GetPathNameTemp(std::string_view str_fmt = "")
	{
		std::string ret = str_fmt.empty() ?
			fmt::format("{}{}", _strPathTemp, _idTemp) :
			fmt::format("{}{}.{}", _strPathTemp, _idTemp, str_fmt);
		++_idTemp;
		return ret;
	}

	/**
	* @brief 创建一个演员，通过指定模型文件
	* @param[in] name 名字
	* @retval 失败返回默认演员，错误写入日志。
	*/
	gcActor CreateActor(std::string_view name);

	/**
	* @brief 返回相机（3d）
	* @note 未设置前就有一个默认的
	*/
	Camera* GetCamera();
	//-----------------------------Sprite------------------------------
	/**
	* @brief 创建默认精灵
	*/
	[[nodiscard]]
	gcSprite CreateSpriteDefault(const Color& col = ColorDef::WHITE);

	/**
	* @brief 创建一个精灵
	* @param[in] spr_id 精灵id
	*/
	gcSprite CreateSprite(const SpriteID& spr_id);
	/**
	* @brief 创建一个精灵
	* @param[in] name 名字，例如“ui.btn0”
	* @param[in] index 下标
	* @retval 失败返回默认精灵，错误产生日志。
	*/
	gcSprite CreateSprite(
		std::string_view name,
		std::size_t index = 0);
	/**
	* @brief 创建一个精灵，随机选中下标
	* @param[in] name 名字，例如“ui.btn0”
	*/
	gcSprite CreateSpriteRandom(std::string_view name)
	{
		// TODO：可优化性能
		return CreateSprite(name, Random::SizeT(0, GetSpriteSheetNum(name) - 1));
	}
	/**
	* @brief 注册一个精灵（动态）
	* @param[in] name 命名
	* @param[in] index 下标
	* @param[in] img 图像
	* @param[in] anchor 锚点
	* @note 注意，此操作是非常慢的
	*/
	bool RegisterSprite(std::string_view name, size_t index, Image* img, const Position& anchor = {});
	/**
	* @brief 检测精灵是否存在
	*/
	bool HasSprite(std::string_view name);
	/**
	* @brief 创建多个精灵，从已加载的精灵表复制
	* @param[in] name 名字，例如“ui.btn0”
	* @param[in] num 数量，为0时表示全部
	* @param[in] index 下标起始
	*/
	std::vector<gcSprite> CreateSpriteMulti(
		std::string_view name,
		std::size_t num = 0,
		std::size_t index = 0);

	/**
	* @brief 复制一个精灵
	*/
	gcSprite CloneSprite(gcSprite& spr);
	gcSprite CloneSprite(const gcSprite& spr)
	{
		return CloneSprite(const_cast<gcSprite&>(spr));
	}
	/**
	* @brief 返回一个文件夹下的所有精灵
	*/
	std::vector<std::string> GetFolderAllSpriteName(std::string_view folder_name);
	/**
	* @brief 返回精灵的sheet有多少张
	*/
	size_t GetSpriteSheetNum(std::string_view name);
	/**
	* @brief 返回精灵的id
	*/
	SpriteID GetSpriteId(std::string_view name, size_t index);
	/**
	* @brief 返回精灵的纹理大小
	*/
	Size GetSpriteTexSize(const SpriteID& spr_id);
	Size GetSpriteTexSize(gcSprite& spr) { return GetSpriteTexSize(spr->GetID()); }
	/**
	* @brief 返回精灵的名字
	*/
	std::string GetSpriteName(const SpriteID& spr_id);
	std::string GetSpriteName(gcSprite& spr) { return GetSpriteName(spr->GetID()); }
	/**
	* @brief 返回精灵的默认锚点
	*/
	Position GetSpriteAnchor(const SpriteID& spr_id);
	Position GetSpriteAnchor(gcSprite& spr) { return GetSpriteAnchor(spr->GetID()); }
	/**
	* @brief 返回精灵的默认颜色
	*/
	Color GetSpriteColor(const SpriteID& spr_id);
	Color GetSpriteColor(gcSprite& spr) { return GetSpriteColor(spr->GetID()); }

	/**
	* @brief 创建精灵动画
	* @param[in] name 动画名（集合）
	* @param[in] state 状态
	* @param[in] dir 方向
	*/
	gcAnimation CreateAnimation(std::string_view name, std::string_view state, unsigned dir = 0);
	gcAnimation CloneAnimation(gcAnimation ani);

	//------------------------Render--------------------------
	/**
	* @brief 创建临时精灵，并绘制
	* @note 不能再调用Render
	*/
	gcSprite RenderSprite(std::string_view name, size_t index = 0);
	gcSprite RenderSpriteDefault();
	/**
	* @brief 创建临时文本，并绘制
	* @note 不能再调用Render
	*/
	gcText RenderText();
	gcAnimation RenderAnimation(std::string_view name, std::string_view state, unsigned dir = 0);

	//------------------------Font--------------------------
	/**
	* @brief 加载字体
	* @param[in] path_name 路径名称
	* @note 0号为默认字体已被占用
	*/
	size_t LoadFont(std::string_view path_name);
	/**
	* @brief 返回加载的字体数量
	*/
	size_t GetFontSize();
	/**
	* @brief 获得字符图像
	* @param[in] info 字符信息
	*/
	CharImage* GetChar(const CharInfo& info);

	/**
	* @brief 创建一个字符精灵
	* @param[in] info 字符信息
	* @param[out] spr 返回的精灵
	* @param[out] spr_outline 返回的精灵（描边），如果描边大小为0，则不会返回
	* @retval 横向偏移距离
	*
	* @note 在横向排列文字时，使用返回值进行偏移
	*/
	float CreateSpriteChar(const CharInfo& info, gcSprite& spr, gcSprite& spr_outline);

	float CreateSpriteChar(const CharInfo& info, gcSprite& spr)
	{
		gcSprite spr_outline;
		return CreateSpriteChar(info, spr, spr_outline);
	}

	/**
	* @brief 创建一个文本
	* @param[in] font_id			字体编号
	* @param[in] font_size			字体大小（单位为像素，英文字母大约为一半大小）
	* @param[in] col				颜色
	* @param[in] font_outline		描边大小
	* @param[in] col_outline		描边颜色
	* @param[in] font_shadow		阴影偏移
	* @param[in] col_shadow			阴影颜色
	* @retval 失败返回nullptr
	*/
	gcText CreateText(
		size_t font_id = 0, unsigned font_size = 16, const Color& col = ColorDef::WHITE,
		unsigned font_outline = 0, const Color& col_outline = ColorDef::BLACK,
		unsigned font_shadow = 0, const Color& col_shadow = ColorDef::BLACK);

	gcText CreateTextDefault()
	{
		gcText ret = CreateText(0, 16, ColorDef::WHITE);
		ret->SetString("Default");
		return ret;
	}
	/**
	* @brief 复制一个文本
	*/
	gcText CloneText(gcText txt, bool copy_str = true)
	{
		gcText ret = CreateText(
			txt->_fontId, txt->_fontSize[0], txt->_col[0],
			txt->_fontSize[1], txt->_col[1],
			txt->_fontSize[2], txt->_col[2]);
		ret->GetCoor()->SetParent(txt->GetCoor()->GetParent());
		ret->_layout = txt->_layout;
		ret->_order = txt->_order;
		ret->_bFormat = txt->_bFormat;
		ret->SetBackground(txt.GetPointer());
		if (copy_str)
			ret->SetString(txt->GetString());
		return ret;
	}
	/**
	* @brief 返回根坐标系 
	* @param[in] i 下标 0作为2d全局使用
	* @retval 不需要用户手动释放，失败返回空
	*/
	Coor* GetRootCoor(size_t i);
	//----------------------Color-----------------------------
	/**
	* @brief 添加一个颜色
	* @param[in] name 名字
	* @param[in] col 颜色值
	*
	* @note 例如 (bg, 0xff123456)，在Text格式化中就可以使用标签{c_bg}修改颜色
	*/
	void AddColor(std::string_view name, const Color& col);

	/**
	  * @brief 返回一个颜色
	  * @param[in] name 通过AddColor添加的颜色，如果是开头为0x，则返回对应十六进制颜色
	  * @retval 失败返回白色，并发出警告
	  *
	  * @note 如果传入16进制颜色，必须是完整的，比如0x00ff00ff
	*/
	Color GetColor(std::string_view name);

	/**
	  * @brief 返回一个颜色，会检查
	*/
	std::optional<Color> GetColorCheck(std::string_view name);

	/**
	  * @brief 从文件加载颜色标签
	  * @note 序列化的csv文件
	*/
	void LoadColorCsv(std::string_view name);


	//-----------------------Other----------------------------
	/**
	* @brief 设置拾取ui的当前order
	*/
	void SetOrderPickup(float order);
	float GetOrderPickup() { return _orderPickup; }

	void SetOrderPickupShow(bool show) { _bOrderPickupShow = show; }
	bool GetOrderPickupShow() { return _bOrderPickupShow; }

	/**
	* @brief 删除输出目录内容
	*/
	void DeleteBinary(bool b_all, bool b_2d, bool b_3d);
	/**
	* @brief 导出所有2d纹理
	*/
	void ExportTexture2D();
	FactoryImp* GetImp() { return _imp; }

	void _render_sprite(Sprite* spr);

	void _add_pickup_sprite(Sprite* spr)
	{
		_vecPickupSprite.push_back(spr);
	}
	void _add_pickup_text(Text* txt)
	{
		_vecPickupText.push_back(txt);
	}
	void _clear_pickup()
	{
		SetOrderPickup(1.0f);
		_vecPickupSprite.clear();
		_vecPickupText.clear();
	}
	void _render_pickup();
private:
	Factory();
	~Factory();

	FactoryImp* _imp;

	// 图像路径 name -> path
	std::unordered_map<std::string, std::string, string_hash, std::equal_to<>> _mapPathImage;
	std::string _strPathModel;	//模型 根目录
	std::string _strPathVoice;	//音频 根目录
	std::string _strPathBinary;	//输出 根目录
	std::string _strPathTemp;	//临时 根目录
	bool _bSetPath;
	bool _bUseBinary;			// 是否使用输出目录
	bool _bOrderPickupShow;		// 拾取检测调试绘图
	std::size_t _idTemp;		//临时文件使用id

	float _orderPickup;			// ui精灵拾取order

	//颜色tag
	std::unordered_map<std::string, Color> _hashTagColor;

	// 拾取检测
	std::vector<Sprite*> _vecPickupSprite;
	std::vector<Text*> _vecPickupText;

	// 动画信息
	std::unordered_map<std::string, AnimationInfo, string_hash, std::equal_to<>> _mapAnimationInfo;

	// Render接口绘制的资源（保留一帧）
	std::vector<gcSprite> _vecSprite;
	std::vector<gcText> _vecText;
	std::vector<gcAnimation> _vecAnimation;

	void _auto_render();
	void _clear_render();

	//init之前会调用一次
	void _init_path();
	void _init_defualt_res();//初始化默认资源
	//init之后，程序结束均调用一次
	void _save_cache();

	// 加载精灵
	void _load_sprite();
    void _load_animation();
	// 从缓存加载
	void _load_sprite_binary();
	// 加载子目录
	void _load_sprite_sub(std::string_view path, std::string_view name, std::string_view path_out);

	// 精灵加载方法
	// 1.SetPath 设置默认的精灵图像路径 
	// 2.RegisterImagePath 设置额外的精灵图像路径
	// 3.进入Start游戏循环后，遍历所有目录，生成到binary/2d，每一个目录单独一个文件夹
	// 4.每一份都有 files.json、sprite.json 两个文件
	// 5.files.json记录文件改动，若文件变化，则重新生成此目录到binary
	// 6.sprite.json记录此目录的所有精灵
	// 7.最后合并所有精灵到_sprGroup
	// 8.发布版本只需要执行第1、2、7步

};

extern Factory* g_factory;

}
#endif