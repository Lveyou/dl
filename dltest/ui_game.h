#pragma once

#include <dl.h>
using namespace dl;

#include "ui_def.h"
#include "ui/dl_ui_manager.h"
#include "ui/dl_ui_panel.h"
#include "ui/dl_ui_list_box.h"
#include "ui/dl_ui_button_sprite.h"

class UIGame : public UI::Scene
{
public:
	UIGame();

	struct numNode
	{
		int data;
		int x;
		int y;
		gcText txt;
	};

	virtual void Update() override;
	virtual void Render() override;
	~UIGame()
	{
	}

	bool _check_click(Point pt, int value);
	void _create_list();
	bool _create_All_num(std::vector<numNode>& vec, size_t data = 1);
	bool _random_remove(std::vector<numNode>& vec, int rmnum);
private:
	UI::Panel* _panel;
	UI::Panel* _panelMenu;



	UI::ListBox* _vecNumList[9];
	Coor* _coor = nullptr;

	std::vector<numNode> _vecNum;
	int _cur_value = -1;
};