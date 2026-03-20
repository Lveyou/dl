/**
* @file		dl_ui_manager.h
* @brief	ui系统 管理器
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
*			单个控件均为左上角为锚点
* @note		ui也使用浮点数为坐标
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "misc/dl_component_use.h"
#include "base/dl_type_def.h"
#include "misc/dl_locator.h"
#include "base/dl_tree.h"
#include "dl_ui_background.h"
#include "render/dl_factory.h"
#include "io/dl_json.h"
#include "ui/dl_ui_panel.h"
#include "ui/dl_ui_sprite.h"
#include "ui/dl_ui_text.h"
#include "ui/dl_ui_msg_box.h"
#include "ui/dl_ui_button_sprite.h"
#include "ui/dl_ui_button_sprite9.h"
#include "ui/dl_ui_button_text_color.h"
#include "ui/dl_ui_button_scale.h"
#include "ui/dl_ui_list_box.h"
#include "ui/dl_ui_edit_box.h"
#include "ui/dl_ui_tree.h"
#include "ui/dl_ui_menu.h"
#include "ui/dl_ui_window.h"
#include "ui/dl_ui_extend.h"

//! UI系统
namespace dl::UI
{
	enum class SizeType
	{
		SMALL,
		NORMAL,
		LARGE,
		LONG,
		MAX_NUM
	};

//! UI系统管理器
class Manager
{
public:
	Manager() :
		_bHide{ false },
		_sizeStandard{},
		_edtFocus{ nullptr },
		_uiScale{1.0f}
	{
		_arrSizeType[SizeType::SMALL] = 32;
		_arrSizeType[SizeType::NORMAL] = 50;
		_arrSizeType[SizeType::LARGE] = 100;
		_arrSizeType[SizeType::LONG] = 120;
		//根面板
		_panelRoot = new Panel;
		_panelRoot->_node = _allPanel.AddRoot(_panelRoot);
	}

	/**
	* @brief 创建一个Panel
	* @param[in] parent 父Panel，nullptr表示自带全局Panel
	* @note 自己order会小于父order
	*/
	Panel* CreatePanel(Panel* parent)
	{
		if (!parent)
			parent = _panelRoot;

		Panel* p = new Panel;
		p->_node = _allPanel.Add(p, parent);
		p->_coor->SetParent(parent->_coor);
		p->_refresh_order();
		return p;
	}
	Panel* CreatePanel()
	{
		return CreatePanel(nullptr);
	}
	/**
	* @brief 删除一个Panel
	* @param[in] del_child 是否删除子节点
	*/
	void DeletePanel(Panel* panel, bool del_child = false)
	{
		if(del_child)
		{
			auto vec = panel->_node->GetChild();
			for(auto& iter : vec)
			{
				DeletePanel(iter->GetValue(), true);
			}
		}
		// 会导致父节点的子节点列表迭代器失效
		_allPanel.Del(panel->_node);
		delete panel;
	}
	/**
	* @brief 删除一个Panel的子节点
	* @param[in] recursion 是否递归删除
	*/
	void DeletePanelChild(Panel* panel, bool recursion = true)
	{
		auto vec = panel->_node->GetChild();
		for (auto& iter : vec)
		{
			DeletePanel(iter->GetValue(), recursion);
		}
	}
	/**
	* @brief 设置panel的父panel
	*/
	void SetPanelParent(Panel* panel, Panel* parent)
	{
		_allPanel.SetParent(panel->_node, parent->_node);
		panel->_coor->SetParent(parent->_coor);
		panel->_refresh_order();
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
	/**
	* @brief 创建一个Locator
	*/
	Locator::SL CreateLocator(std::string_view name);
	/**
	* @brief 创建一个ListBox
	*/
	ListBox* CreateListBox(std::string_view name);

	//-------------------------------默认（创建失败时会使用）---------------------------
	enum class ButtonStyle
	{
		SMALL,
		NORMAL,
		LARGE,
		LONG,
		CLOSE,
		SWITCH,
		BOX,
	};

	UI::Text* CreateTextDefault();
	MsgBox* CreateMsgBoxDefault();
	ButtonSprite* CreateButtonSpriteDefault(ButtonStyle style = ButtonStyle::NORMAL);
	Background* CreateBackgroundDefault();
	ListBox* CreateListBoxDefault(bool add_text = false);
	EditBox* CreateEditBoxDefault(bool single_line = true);
	Tree* CreateTreeDefault();
	Menu* CreateMenuDefault();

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
	* @brief 设置ui缩放
	*/
	void SetScale (float s)
	{ 
		_uiScale = s;
		_refresh_scale();
	}
	/**
	* @brief 设置ui标准大小，窗口缩放后，ui会自动缩放
	* @note 必须创建窗口之后调用
	*/
	void SetStandardSize(const Size& size)
	{
		if (!g_system->IsWindowExist())
		{
			log_err("必须创建窗口之后调用！");
			return;
		}
		_sizeStandard = size;
		_refresh_standard_size();
	}
	Size GetStandardSize()
	{
		return Any::Zero(_sizeStandard) ?
			g_system->GetWindowSize() : _sizeStandard;
	}
	/**
	* @brief 返回ui缩放
	*/
	float GetScale()
	{
		return _uiScale;
	}

	const NTree<Panel*>& GetPanelAll()
	{
		return _allPanel;
	}

	void RefreshLang()
	{
		for (auto& node : _allPanel)
		{
			node->GetValue()->_refresh_lang();
		}
	}

	/**
	* @brief Components克隆
	* @note 由于类型信息丢失，只能枚举克隆
	*/
	/*Components* CloneCpt(Components* cpt)
	{
		if (auto p = cpt->Cast<UI::Text>())
			return p->Clone()->GetCpt();
		if (auto p = cpt->Cast<UI::ButtonSprite>())
			return p->Clone()->GetCpt();
		assert(0);
		return nullptr;
	}*/

	//! 设置是否隐藏ui
	void SetHide(bool hide)
	{
		_bHide = hide;
	}

	//! 是否隐藏ui
	bool IsHide()
	{
		return _bHide;
	}

	EditBox* GetFocusEditBox() { return _edtFocus; }

	//! 设置激活输入框
	void SetFocusEditBox(EditBox* edt, bool focus = true);

	/**
	* @brief 绘制调试信息
	*/
	void RenderDebug();
	void RenderDebugElementData(Coor* coor, const Cpt::ElementData& elem_data);

	~Manager()
	{
		for (auto& node : _allPanel)
		{
			delete node->GetValue();
		}
		_release();
	}

	//! system调用
	void _update_pre();
	void _update();
	void _render();

	//! 窗口大小变化时调用
	void _resize();
	void _resize_panel_root();

	//! 输入时调用
	void _on_char(char32_t ch);
	//! 按键操作
	void _on_key(int action, bool ctrl);
private:
	//! 所有面板
	NTree<Panel*> _allPanel;
	//! 根面板
	Panel* _panelRoot;

	//! 当前ui缩放
	Float _uiScale;
	Size _sizeStandard;// 标准大小

	bool _bDebug;// 调试绘图
	bool _bHide;// 隐藏ui界面

	EditBox* _edtFocus;// 焦点输入框

	// 默认ui大小
	ArrayEnum<Float, SizeType::MAX_NUM> _arrSizeType;

	//-------------------------模板--------------------------
	//! 直接保存实例，通过Clone复制，这样效率最高
	std::unordered_map<std::string, Text*, string_hash, std::equal_to<>> _allText;
	std::unordered_map<std::string, MsgBox*, string_hash, std::equal_to<>> _allMsgBox;
	std::unordered_map<std::string, ButtonSprite*, string_hash, std::equal_to<>> _allBtnSprite;
	std::unordered_map<std::string, Background*, string_hash, std::equal_to<>> _allBackground;
	std::unordered_map<std::string, Locator::SL, string_hash, std::equal_to<>> _allLocator;
	std::unordered_map<std::string, ListBox*, string_hash, std::equal_to<>> _allListBox;


	//! 进行预读取，保证按依赖顺序加载
	struct RegKey
	{
		ElementType _type;
		std::string _name;
		json _json;

		bool operator<(const RegKey& b) const
		{
			return _type < b._type;
		}
	};
	std::list<RegKey> _allReg;

	void _reg_text(json& j, const std::string& name);
	void _reg_msg_box(json& j, const std::string& name);
	void _reg_button(json& j, const std::string& name);
	void _reg_background(json& j, const std::string& name);
	void _reg_locator(json& j, std::string_view name);
	void _reg_list_box(json& j, std::string_view name);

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
		for (auto& iter : _allListBox)
			delete iter.second;
	}

	void _refresh_scale()
	{
		_panelRoot->_coor->SetScale(_uiScale);
		_resize_panel_root();
	}
	void _refresh_standard_size();

	void _debug_render();
};


}

namespace dl
{
// panel可能是全局的，注意生命周期
extern UI::Manager* g_ui;
}


#endif