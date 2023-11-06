#include "ui/dl_ui_list_box.h"

#include "ui/dl_ui_manager.h"

namespace dl::UI
{

dl::UI::ListBox* ListBox::Create(Panel* item)
{
	ListBox* ret = new ListBox;
	ret->_panel = g_ui->CreatePanel(nullptr);
	ret->_item = item;
	ret->_init();
	
	return ret;
}

void ListBox::_init()
{
	_panel->SetAutoRun(false);
	_panel->SetAutoCoor(false);
	_item->SetAutoRun(false);// 不可见
	_item->SetAutoCoor(false);
	_item->GetCoor()->SetParent(_panel->GetCoor());
	g_ui->SetPanelParent(_item, _panel);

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
		if (_cur != -1)
		{
			_cur = -1;
			_bSelectChange = true;
		}
	}
	// 剩余可选中数量
	std::size_t num = _selectLimit;
	if (i_select != -1)
		--num;
	if (_cur != i_select)
	{
		_cur = i_select;
		_bSelectChange = true;
	}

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

}
