#include "dl_ui_tree.h"

#ifndef DL_DISABLE_RENDER

namespace dl::UI
{

void Tree::_init()
{
	_panel = g_ui->CreatePanel();
	_panel->SetAutoRun(false);
	_panel->SetAutoCoor(false);
}

}

#endif