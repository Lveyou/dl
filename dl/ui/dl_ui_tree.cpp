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
	_panel->SetOrderMode(Panel::FORCE);
	_item->SetAutoRun(false);
}

void Tree::_set_panel_parent(UI::Panel* panel, UI::Panel* parent)
{
	g_ui->SetPanelParent(panel, parent);
}

void Tree::_delete_panel_child(UI::Panel* panel)
{
	g_ui->DeletePanelChild(panel);
}

void Tree::_refresh_pos()
{
	if (!_fnSetPosition)
		return;

	std::function<void(UI::Panel* panel, size_t i, size_t extra)> fn_refresh =
		[&](UI::Panel* panel, size_t i, size_t extra) {
		// 设置位置
		_fnSetPosition(panel, i, extra);

		size_t i_child = 0;
		size_t num_child_last = 1;
		for (auto& iter : panel->GetChildAll())
		{
			fn_refresh(iter, i_child++, num_child_last);
			num_child_last += iter->GetChildNum(true);
		}
		};
	// 假设第0个为 tree的根节点
	fn_refresh(_panel->GetChild(0), 0, 0);
}

}

#endif