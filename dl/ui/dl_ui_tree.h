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
	template<typename T>
	using Callback = std::function<void(const T& v, UI::Panel* panel)>;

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
		_panel->Update();
	}

	void Render()
	{
		_panel->Render();
	}
	/**
	* @brief 按树构建ui
	* @param[in] cb 单个元素构建回调
	*/
	template<typename T>
	void Refresh(const NTree<T>& tree, Callback<T> cb)
	{
		_delete_panel_child(_panel);

		using TreeNode = NTree<T>::Node;
		const TreeNode* p = tree.GetRoot();
		if (!p)
			return;
		// 由于根节点只能有一个，不作为ui绘制
		UI::Panel* parent = nullptr;
		const std::vector<TreeNode*>& vec = p->GetChild();
		for (const TreeNode* child : vec)
		{
			UI::Panel* panel = _item->Clone();
			_set_panel_parent(panel, parent);
			cb(child->GetValue(), panel);
		}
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
		/*for (auto iter : _treePanel)
		{
			iter->GetValue()->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		}*/
	}


	//! 设置大小
	void SetSize(const Size& size)
	{
		_panel->SetSize(size);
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
	void _set_panel_parent(UI::Panel* panel, UI::Panel* parent);
	void _delete_panel_child(UI::Panel* panel);
};
}

#endif