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

}
