/**
* @file		DND.UI.ListBox.ixx
* @brief	UI之列表框
*
*
* @version	1.0
* @author	lveyou
* @date		22-12-17
*
* @note		出于多选支持，不使用over
*/
#pragma once

#include "dl_component.h"
#include "ui/dl_ui_background.h"
#include "ui/dl_ui_panel.h"

namespace dl::UI
{

//! ui列表框
class ListBox
{
public:
	/**
	* @brief 创建列表框
	* @param[in] panel 元素模板
	* @note 背景用于裁剪
	*/
	static ListBox* Create(Panel* item);

	void Update()
	{
		_bSelectChange = false;
		
		std::size_t i_select = -1;
		for (std::size_t i = 0; i < _allItem.size(); ++i)
		{
			Panel* panel = _allItem[i];
			panel->Update();
			if (g_input->KeyUp(MouseCode::LEFT) && panel->IsPickup())
			{// 选中
				i_select = i;
			}
		}
		// 合法性处理（保证选中数量不超出设置）
		_limit_select(i_select);
	}

	void Render()
	{
		for (Panel* panel : _allItem)
		{
			panel->Render();
		}
	}

	Panel* PushBackItem()
	{
		Panel* ret = _item->Clone();
		ret->GetCoor()->SetPosition(_locItem.Get(_allItem.size()));
		_allItem.push_back(ret);
		return ret;
	}

	bool IsPickup()
	{
		return _panel->IsPickup();
	}

	//! 设置绘制顺序
	void SetOrder(float order)
	{
		//_bg->SetOrder(order);
		//_sprOver->SetOrder(Math::OffsetOrder(order, 0, 0, -2));
		_item->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		for (Panel* panel : _allItem)
		{
			panel->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		}
		//_sprSelect->SetOrder(Math::OffsetOrder(order, 0, 0, -4));
	}

	//! 设置子元素的定位器
	void SetItemLocator(const Locator& loc)
	{
		_locItem = loc;
	}

	//! 设置大小
	void SetSize(const Size& size)
	{
		_panel->SetBackgroundSize(size);
		_cptElemData._size = toPosition(size);
	}

	Coor* GetCoor() { return _panel->GetCoor(); }

	Components* GetCpt() { return &_cpt; }

	[[deprecated]]
	Panel* GetPanel() { return _panel; }

	~ListBox()
	{
	}
private:
	ListBox() :
		_cpt{ this },
		_cur{ -1_zu },
		_selectLimit{ 1 }
	{
		_init_cpt();
	}

	Panel* _panel;
	Panel* _item; // 模板
	std::vector<Panel*> _allItem;
	Locator _locItem;// item布局
	std::vector<std::size_t> _vecSelect;// 选中
	size_t _cur;// 当前选中，单选使用（性能考虑）
	size_t _selectLimit;// 选中数量限制
	bool _bSelectChange;// 选中此帧被修改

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
		_cptDeleteThis = std::bind(&ListBox::_delete_this, this);
		_cptSetOrder = std::bind(&ListBox::SetOrder, this, std::placeholders::_1);
		_cptUpdate = std::bind(&ListBox::Update, this);
		_cptRender = std::bind(&ListBox::Render, this);
		_cptGetCoor = std::bind(&ListBox::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptUpdate);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor); 
		
		_cpt.PushBack(&_cptElemData);
	}
	
	void _init();


	void _limit_select(std::size_t i_select);
};
}
