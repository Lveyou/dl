#include "dl_ui_tree.h"

#ifndef DL_DISABLE_RENDER
#include "ui/dl_ui_manager.h"

namespace dl::UI
{

void Tree::_init()
{
	_panel = g_ui->CreatePanel();
	_panel->SetAutoRun(false);
	_panel->SetAutoCoor(false);
}

void Tree::_set_panel_parent(UI::Panel* panel, UI::Panel* parent)
{
	g_ui->SetPanelParent(panel, parent);
}

void Tree::_delete_panel_child(UI::Panel* panel)
{
	g_ui->DeletePanelChild(panel);
}

}

#endif