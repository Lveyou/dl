/**
* @file		DND.UI.ListBox.ixx
* @brief	UI之树
*
*
* @version	1.0
* @author	lveyou
* @date		24-02-26
*
* @note		树结构，类似于资源管理器的树
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "misc/dl_component.h"
#include "ui/dl_ui_background.h"
#include "ui/dl_ui_panel.h"

namespace dl::UI
{

//! ui树
class Tree
{
public:
	/**
	* @brief 创建列表框
	* @param[in] panel 元素模板
	* @note 背景用于裁剪
	*/
	static Tree* Create(Panel* item)
	{
		Tree* ret = new Tree;
		ret->_item = item;
		ret->_init();
		return ret;
	}

	void Update()
	{

	}

	void Render()
	{
		
	}
	//std::function<void(const T& v, Panel* panel)>
	template<typename T, typename F>
	void Set(const NTree<T>& tree, F func)
	{
		_treePanel.Copy(tree, func);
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
		for (auto iter : _treePanel)
		{
			iter->GetValue()->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		}
	}


	//! 设置大小
	void SetSize(const Size& size)
	{
		_panel->SetBackgroundSize(size);
		_cptElemData._size = toPosition(size);
	}

	Coor* GetCoor() { return _panel->GetCoor(); }

	Components* GetCpt() { return &_cpt; }


	~Tree()
	{
	}
private:
	Tree() :
		_cpt{ this }
	{
		_init_cpt();
	}

	Panel* _panel;
	Panel* _item;
	NTree<Panel*> _treePanel;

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
		_cptDeleteThis = std::bind(&Tree::_delete_this, this);
		_cptSetOrder = std::bind(&Tree::SetOrder, this, std::placeholders::_1);
		_cptUpdate = std::bind(&Tree::Update, this);
		_cptRender = std::bind(&Tree::Render, this);
		_cptGetCoor = std::bind(&Tree::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptUpdate);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor); 
		
		_cpt.PushBack(&_cptElemData);
	}
	
	void _init();
};
}

#endif