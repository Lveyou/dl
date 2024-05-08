#include "ui/dl_ui_list_box.h"

#ifndef DL_DISABLE_RENDER
#include "ui/dl_ui_manager.h"

namespace dl::UI
{

dl::UI::ListBox* ListBox::Create(Panel* item)
{
	ListBox* ret = new ListBox;
	ret->_item = item;
	ret->_init();
	
	return ret;
}

void ListBox::_init()
{
	_panel = g_ui->CreatePanel();
	_panel->SetAutoRun(false);
	_panel->SetAutoCoor(false);
	_coorItem->SetParent(_panel->GetCoor());
	_item->SetAutoRun(false);// 不可见
	_item->SetAutoCoor(false);
	_item->GetCoor()->SetParent(_coorItem);

	SetOrder(Z_DEFAULT_UI);

	_cptElemData._hv = Align::LT;
	_cptElemData._size = toPosition(_panel->GetSize());// 初始为0
}

void ListBox::_limit_select(std::size_t i_select)
{
	if (_selectLimit == 0)
	{
		for (Panel* panel : _allItem)
		{
			panel->SetSelectAll(false);
		}
		if (_curSelect != -1)
		{
			_curSelect = -1;
			_bSelectChange = true;
		}
	}
	// 剩余可选中数量（当前设为选中）
	std::size_t num = _selectLimit;
	if (i_select != -1)
	{
		--num;
		if (_curSelect != i_select)
		{
			_curSelect = i_select;
			_bSelectChange = true;
		}
	}

	// 其余设为选中
	for (std::size_t i = 0; i < _allItem.size(); ++i)
	{
		if (i == i_select)
		{
			continue;
		}
		Panel* panel = _allItem[i];
		if (panel->GetSelect())
		{
			if (num)
				--num;
			else
			{
				panel->SetSelectAll(false);
				_bSelectChange = true;
			}
		}
	}
}

void ListBox::Clear()
{
	for (Panel* item : _allItem)
		g_ui->DeletePanel(item);
	_allItem.clear();
}

dl::UI::ListBox* ListBox::Clone()
{
	ListBox* ret = new ListBox;
	ret->_item = _item->Clone();
	ret->_item->GetCoor()->SetParent(ret->_coorItem);
	ret->_panel = _panel->Clone();
	ret->_coorItem->SetParent(ret->_panel->GetCoor());
	ret->_locItem = _locItem;
	ret->_locItem.Reset();
	ret->_curSelect = _curSelect;
	ret->_selectLimit = _selectLimit;
	ret->_scroll = _scroll;
	ret->_scrollK = _scrollK;
	ret->_num = _num;
	ret->_bSelectChange = _bSelectChange;

	for (Panel* p : _allItem)
	{
		Panel* p1 = p->Clone();
		p1->GetCoor()->SetParent(ret->_coorItem);
		p1->GetCoor()->SetPosition(ret->_locItem.Get(ret->_allItem.size()));
		ret->_allItem.push_back(p1);
	}
	ret->_vecSelect = _vecSelect;
	return ret;
}

}

#endif
