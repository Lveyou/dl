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

#ifndef DL_DISABLE_RENDER
#include "misc/dl_component.h"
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

	ListBox* Clone();

	void Update()
	{
		_bSelectChange = false;
		
		// 滚轮处理
		Position wheel = g_input->GetScrollDelta();
		if (wheel[1] && _panel->IsPickup())
		{
			_scroll += wheel[1] * _locItem.GetDy() * _scrollK;
			_limit_scroll();
			_refresh_scroll();
			// 响应滚轮后置空
			g_input->ClearScrollDelta();
		}

		std::size_t i_select = -1;
		size_t cur = _calc_scroll();
		size_t num = (std::min)(_allItem.size(), cur + _num);
		for (std::size_t i = cur; i < num; ++i)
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
		// size_t cur = _calc_scroll();
		// size_t num = (std::min)(_allItem.size(), cur + _num);
		// for (std::size_t i = cur; i < num; ++i)
		// {
		// 	Panel* panel = _allItem[i];
		// 	panel->Render();
		// }
	}

	Panel* PushBackItem()
	{
		Panel* ret = _item->Clone();
		ret->GetCoor()->SetPosition(_locItem.Get(_allItem.size()));
		_allItem.push_back(ret);
		return ret;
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
		if (_bSelectChange)
			return _curSelect;
		return -1;
	}
	/**
	* @brief 返回第i个
	*/
	Panel* Get(std::size_t i)
	{
		if (i >= _allItem.size())
		{
			log_err0("越界！");
			return nullptr;
		}
		return _allItem[i];
	}
	/**
	* @brief 返回选中下标
	*/
	std::size_t GetSelectIndex()
	{
		return _curSelect;
	}
	/**
	* @brief 返回选中元素
	*/
	Panel* GetSelect()
	{
		if (_curSelect >= _allItem.size())
			return nullptr;
		return Get(_curSelect);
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
		_panel->SetSize(size);
		_cptElemData._size = toPosition(size);
	}

	Coor* GetCoor() { return _panel->GetCoor(); }

	Components* GetCpt() { return &_cpt; }

	/**
	* @brief 设置显示多少个
	* @retval -1表示所有
	*/
	void SetNum(std::size_t i)
	{
		_num = i;
	}
	/**
	* @brief 设置滚轮操作倍数
	* @retval 越大就翻页越快
	*/
	void SetScrollK(Float k)
	{
		_scrollK = k;
	}

	[[deprecated]]
	Panel* GetPanel() { return _panel; }

	~ListBox()
	{
		delete _coorItem;
	}
private:
	ListBox() :
		_cpt{ this },
		_curSelect{ std::string::npos },
		_selectLimit{ 1 },
		_scroll{ 0 },
		_scrollK{ 1.0f }, 
		_num{ std::string::npos }
	{
		_init_cpt();
		_coorItem = Coor::Create();
	}

	Panel* _panel;
	Coor* _coorItem;
	Panel* _item; // 模板
	Locator _locItem;// item布局
	size_t _curSelect;// 当前选中，单选使用（性能考虑）
	size_t _selectLimit;// 选中数量限制
	Float _scroll;// 滚轮位置（正值）
	Float _scrollK;// 滚轮操作倍数
	size_t _num;// 显示数量
	bool _bSelectChange;// 选中此帧被修改
	std::vector<Panel*> _allItem;
	std::vector<std::size_t> _vecSelect;// 选中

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

	// 计算滚轮位置
	size_t _calc_scroll()
	{
		return (size_t)((_scroll + 1.0_f) / _locItem.GetDy());
	}
	void _limit_scroll()
	{
		if (_scroll < 0)
			_scroll = 0;
		if (_allItem.size() <= _num)
			_scroll = 0;
		else
		{
			Float max = (_allItem.size() - _num) * _locItem.GetDy();
			if (_scroll > max)
				_scroll = max;
		}
	}
	void _refresh_scroll()
	{
		_coorItem->SetPosition({ 0, -_scroll });
	}
};
}

#endif