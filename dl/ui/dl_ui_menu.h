/**
* @file		dl_ui_menu.h
* @brief	UI之菜单
*
*
* @version	1.0
* @author	lveyou
* @date		25-02-19
*
* @note		
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "misc/dl_component.h"
#include "ui/dl_ui_background.h"
#include "ui/dl_ui_panel.h"

namespace dl::UI
{
enum class MenuNodeType
{
	ROOT,		// 根
	GROUP,		// 组
	ELEMENT		// 元素
};
struct MenuNode
{
	std::string _spr0;
	std::string _spr1;
	std::string _str;
	KeyCode _alt;
	KeyCode _hotkey0;
	KeyCode _hotkey1;
};
struct MenuNodeUI
{
	// 图标（开关）	文本（Alt控制键）	快捷键
	gcSprite _spr;
	gcText _txt;
	gcText _txtHotkey;
};
//! ui菜单
class Menu
{
public:

	/**
	* @brief 创建菜单
	* @param[in] panel 元素模板
	*/
	static Menu* Create(Panel* item)
	{
		Menu* ret = new Menu;
		ret->_item = item;
		ret->_init();
		return ret;
	}
	

	void Update()
	{
		_panel->Update();
	}

	void Render()
	{
	}
	/**
	* @brief 按树构建ui
	* @param[in] tree 树
	*/
	void Refresh(const NTree<MenuNode>& tree)
	{
		
	}

	void Clear();

	bool IsPickup()
	{
		return _panel->IsPickup();
	}
	/**
	* @brief 选中状态变更
	* @retval -1表示未变更
	*/
	std::size_t IsSelectChange()
	{
		/*if (_bSelectChange)
			return _curSelect;*/
		return -1;
	}

	/**
	* @brief 返回选中下标
	*/
	std::size_t GetSelectIndex()
	{
		return 0;
	}
	/**
	* @brief 返回选中元素
	*/
	Panel* GetSelect()
	{
		return nullptr;
	}

	//! 设置绘制顺序
	void SetOrder(float order)
	{
		_panel->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
	}


	//! 设置大小
	void SetSize(const Size& size)
	{
		_panel->SetSize(size);
		_cptElemData._size = toPosition(size);
	}

	Coor* GetCoor() { return _panel->GetCoor(); }

	Components* GetCpt() { return &_cpt; }


	~Menu()
	{
	}
private:
	Menu() :
		_cpt{ this }
	{
		_init_cpt();
	}

	Panel* _panel;
	Panel* _item;

	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Update _cptUpdate;
	Cpt::Render _cptRender;
	Cpt::GetCoor _cptGetCoor;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; } 

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&Menu::_delete_this, this);
		_cptSetOrder = std::bind(&Menu::SetOrder, this, std::placeholders::_1);
		_cptUpdate = std::bind(&Menu::Update, this);
		_cptRender = std::bind(&Menu::Render, this);
		_cptGetCoor = std::bind(&Menu::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptUpdate);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor); 
		
		_cpt.PushBack(&_cptElemData);
	}
	
	void _init();
	void _refresh_pos();
};
}

#endif