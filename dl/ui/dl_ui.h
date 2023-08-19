/**
* @file		dl_ui.h
* @brief	ui系统
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-31
* 
* @note		设计原则
*			1、任何控件，用户可以单独使用
*			2、状态变化为瞬间，动画效果为渐变
*			3、Manager拥有Panel树、Panel拥有Element列表
* @note		Z_DEFAULT_UI 作为UI的Panel、元素的默认order
*/
#pragma once

#include "dl_component.h"
#include "base/dl_type_def.h"
#include "misc/dl_locator.h"
#include "base/dl_tree.h"
#include "dl_ui_background.h"
#include "render/dl_factory.h"
#include "ui/dl_ui_sprite.h"
#include "ui/dl_ui_text.h"
#include "ui/dl_ui_msg_box.h"
#include "ui/dl_ui_button.h"
#include "io/dl_json.h"

namespace dl::UI
{
class Panel
{
	friend class Manager;
public:
	/**
	* @brief 添加一个Element
	*/
	void Add(Components* cpts);

	/**
	* @brief 添加多个Element，通过json文件
	*/
	void Add(std::string_view json_path);

	/**
	* @brief 设置 像素位置
	*/
	void SetPosPixel(const Position& pos_pixel)
	{
		_posPixel = pos_pixel;
		_coor->SetPosition(_posPixel);
	}
	void DtPosPixel(const Position& dt)
	{
		_posPixel += dt;
		_coor->DtPosition(dt);
	}
	/**
	* @brief 设置 比例位置
	*/
	void SetPosScale(const Position& pos_scale)
	{
		_posScale = pos_scale;
		_bNeedRefreshPos = true;
	}
	/**
	* @brief 设置Locator
	*/
	void SetLocator(const Locator::SL& sl)
	{
		_locator = { sl };
		_bNeedRefreshLocator = true;
	}

	/**
	* @brief 执行逻辑
	* @node 默认情况会自动调用
	*/
	void Update();
	void Render();

	/**
	* @brief 设置是否自动执行
	*/
	void SetAutoRun(bool auto_run) { _bAutoRun = auto_run; }

	/**
	* @brief 执行了Render
	*/
	bool IsRender() { return _bRender; }

	/**
	* @brief 返回被点击的元素
	* @retval 没有返回-1
	*/
	size_t GetIndexCilck()
	{
		size_t i = 0;
		for (auto& iter : _ele)
		{
			if (auto cpt = iter->Get<Cpt::IsClick>())
			{
				if (cpt->Call())
					return i;
			}
			++i;
		}
		return -1;
	}

	/**
	* @brief index元素是否open状态
	* @retval 失败返回false，并输出日志
	*/
	bool IsIndexOpen(size_t index)
	{
		if (index >= _ele.size())
		{
			log_err("越界！");
			return false;
		}
		if (auto cpt = _ele[index]->Get<Cpt::IsOpen>())
		{
			return cpt->Call();
		}

		log_err("对象没有Open组件！");
		return false;
	}

	/**
	* @brief 返回大小
	* @param 背景存在则根据背景大小，不存在则根据Locator
	*/
	Size GetSize()
	{
		if (_bg)
		{
			return _bg->GetSize();
		}
		return _locator.GetSize();
	}

	void SetBackgroundSize(const Size& size)
	{
		if (!_bg)
			_bg = Background::Create();
		gcSprite spr = g_factory->CreateSpriteDefault(ColorDef::NONE);
		spr->SetQuad(createQuad(size, false));

		_bg->Set(spr);
		_bg->GetCoor()->SetParent(_coor);
	}


private:
	Panel() :
		_order{ Z_DEFAULT_UI },
		_bAutoRun{ true },
		_bNeedRefreshPos{ false },
		_bNeedRefreshLocator{ false },
		_bDisableLocator{ false },
		_bUpdate{ false },
		_bRender{ false },
		_posPixel{},
		_posScale{},
		_bg{ nullptr }
	{
		_coor = Coor::Create();
	}
	~Panel()
	{
		//删除元素
		for (auto& iter : _ele)
		{
			if (auto cpt = iter->Get<Cpt::DeleteThis>())
			{
				cpt->Call();
			}
		}
		delete _bg;
		delete _coor;
	}
	std::vector<Panel*> _child;//子面板
	std::vector<Components*> _ele;//子元素

	Coor* _coor;
	float _order;

	bool _bAutoRun;//自动运行
	bool _bNeedRefreshPos; //更新位置
	bool _bNeedRefreshLocator; //重新定位
	bool _bDisableLocator;//暂未使用
	bool _bUpdate;//此帧运行
	bool _bRender;//此帧运行

	//树节点引用
	NTree<Panel*>::Node* _node;

	//location
	Position _posPixel;
	Position _posScale;

	//locator
	Locator _locator;

	//背景
	Background* _bg;


	void _refresh_lang()
	{

	}

	void _refresh_pos(const Size& size);

	//! 更新大小
	void _refresh_size(const Size& size)
	{
		for (auto& iter : _ele)
		{
			if (UI::Sprite* spr = iter->Cast<UI::Sprite>())
			{
				if (Every::Zero(spr->GetSize()))
				{
					spr->SetMode(size, spr->GetMode());
				}
			}
		}
	}
};

enum class ElementType
{
	UNKNOWN = -1,
	BACKGROUND,
	TEXT,
	BUTTON,
	MSG_BOX
};

inline ElementType String2ElementType(std::string_view str)
{
	if (str == "text")
		return ElementType::TEXT;
	else if (str == "msg_box")
		return ElementType::MSG_BOX;
	else if (str == "button")
		return ElementType::BUTTON;
	else if (str == "background")
		return ElementType::BACKGROUND;
	else
	{
		log_err("未知的type字段：{}", str);
		return ElementType::UNKNOWN;
	}
}

class Manager
{
public:
	Manager()
	{
		//根面板
		_panelRoot = new Panel;
		_panelRoot->_node = _allPanel.Add(_panelRoot, nullptr);
	}

	/**
	* @brief 创建一个Panel
	* @param[in] parent 父Panel，nullptr表示自带全局Panel
	* @note 自己order会小于父order
	*/
	Panel* CreatePanel(Panel* parent = nullptr)
	{
		if (!parent)
			parent = _panelRoot;

		Panel* p = new Panel;
		p->_order = Math::OffsetOrder(parent->_order, 0, -1);
		p->_node = _allPanel.Add(p, parent);
		return p;
	}

	Panel* GetPanelRoot()
	{
		return _panelRoot;
	}

	//-----------------------------已注册元素创建（不会返回失败）-------------------------
	/**
	* @brief 创建一个UI::Text
	*/
	UI::Text* CreateText(std::string_view name);
	/**
	* @brief 创建一个Text，忽略UI::Text的额外的信息
	*/
	gcText CreateTextOnly(std::string_view name);
	/**
	* @brief 创建一个MsgBox
	*/
	MsgBox* CreateMsgBox(std::string_view name);
	/**
	* @brief 创建一个ButtonSprite
	*/
	ButtonSprite* CreateButtonSprite(std::string_view name);
	/**
	* @brief 创建一个Background
	*/
	Background* CreateBackground(std::string_view name);

	//-------------------------------默认（创建失败时使用）---------------------------
	enum class ButtonStyle
	{
		SMALL,
		NORMAL,
		LARGE,
		CLOSE,
	};


	MsgBox* CreateMsgBoxDefault();
	ButtonSprite* CreateButtonSpriteDefault(ButtonStyle style = ButtonStyle::NORMAL);
	Background* CreateBackgroundDefault();


	/**
	* @brief 注册一个东西
	*/
	void Register(std::string_view json_path);
	/**
	* @brief 真正注册操作
	*/
	void RegisterEnd();

	/**
	* @brief 注册多个，传入目录。会调用RegisterEnd
	*/
	void RegisterAll(std::string_view path);

	/**
	* @brief 设置拾取ui的当前order
	*/
	void SetOrderPickup(float order) { _orderPickup = order; }

	float GetOrderPickup() { return _orderPickup; }

	auto& GetPanelAll()
	{
		return _allPanel;
	}

	void RefreshLang()
	{
		for (auto& node : _allPanel)
		{
			(*node)->_refresh_lang();
		}
	}
	/**
	* @brief 绘制调试信息
	*/
	void RenderDebug()
	{
		//_mulPriCoor.Clear();
		//_mulPriQuad.Clear();
		//
		for (auto& node : _allPanel)
		{
			Panel* panel = **node;
			if (!panel->IsRender())
				continue;
			//Panel Coor
			//Primitive::Coor* pri_coor = _mulPriCoor.Get(panel->_coor);
			//pri_coor->Render();
			////组件处理
			//for (Components* cpts : panel->_ele)
			//{
			//	if (Cpt::ElementData* cpt = cpts->Get<Cpt::ElementData>())
			//	{
			//		Primitive::QuadLine* pri_quad = _mulPriQuad.Get();
			//		pri_quad->GetCoor()->SetParent(panel->_coor);
			//		pri_quad->Set(createQuad(cpt->_size, false) + cpt->GetOffset());
			//		pri_quad->SetColor(ColorDef::PURPLE);
			//		pri_quad->Render();
			//	}
			//}
		}
	}

	~Manager()
	{
		for (auto& node : _allPanel)
		{
			delete node->_v;
		}
		_release();
	}

	//! system调用
	void _update()
	{
		_allPanel.ForEach([&](Panel* p){
				if (p->_bAutoRun)
					p->Update();
			});
	}
	void _render()
	{
		_allPanel.ForEach([&](Panel* p){
				if (p->_bAutoRun)
					p->Render();
			});
	}
	void _pre_update()
	{
		_allPanel.ForEach([&](Panel* p) {
			p->_bUpdate = false;
			p->_bRender = false;
			});
	}


	//! 窗口大小变化时调用
	void _resize(const Size& size)
	{
		_panelRoot->SetBackgroundSize(size);
		//根面板的所有子面板更新位置
		for (auto* node : _panelRoot->_node->_child)
		{
			(*node)->_refresh_pos(size);
		}

		//和窗口大小相关
		auto fn = [&](Panel* p)
			{
				p->_refresh_size(size);
			};
		_allPanel.ForEach(fn);
	}
private:
	//! 所有面板
	NTree<Panel*> _allPanel;
	//! 根面板
	Panel* _panelRoot;

	//! 当前ui缩放
	Float _uiScale;

	float _orderPickup;

	//-------------------------模板--------------------------
	//! 直接保存实例，通过Clone复制，这样效率最高
	std::unordered_map<std::string, Text*> _allText;
	std::unordered_map<std::string, MsgBox*> _allMsgBox;
	std::unordered_map<std::string, ButtonSprite*> _allBtnSprite;
	std::unordered_map<std::string, Background*> _allBackground;


	//! 进行预读取，保证按依赖顺序加载
	struct RegKey
	{
		ElementType _type;
		std::string _name;
		std::string _json;//编译器bug，不能直接保存json _j

		bool operator<(const RegKey& b)
		{
			return _type < b._type;
		}
	};
	std::list<RegKey> _allReg;

	void _reg_text(json& j, const std::string& name);
	void _reg_msg_box(json& j, const std::string& name);
	void _reg_button(json& j, const std::string& name);
	void _reg_background(json& j, const std::string& name);

	void _release()
	{
		for (auto& iter : _allText)
			delete iter.second;
		for (auto& iter : _allMsgBox)
			delete iter.second;
		for (auto& iter : _allBtnSprite)
			delete iter.second;
		for (auto& iter : _allBackground)
			delete iter.second;
	}

	//----------------------调试绘图------------------------
	//MemoryBank<Primitive::Coor> _mulPriCoor;
	//MemoryBank<Primitive::QuadLine> _mulPriQuad;
};


}

namespace dl
{
// panel可能是全局的，注意生命周期
extern UI::Manager* g_ui;
}


