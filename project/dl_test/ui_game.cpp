#include "ui_game.h"

UIGame::UIGame()
{
	_coor = Coor::Create();
	g_gfx->SetCoor(_coor);
	uint32_t v =Crypto::HashCrc32(CreateBufferView("lveyou"));
	auto x = Crypto::HashMd5(CreateBufferView("lveyou"));
	std::string str = to_string_hex(CreateBufferView(x));

	_panel = g_ui->CreatePanel();
	_panel->SetPosScale({ 0.0f, 0.0f });
	_panel->SetPosPixel(POS_CONTENT);
	_panel->SetAutoRun(false);

	UI::Panel* panel_menu = g_ui->CreatePanel();
	panel_menu->SetLocator(createLocatorX(128, 1));
	panel_menu->SetPosPixel({ 400, 0 });
	g_ui->SetPanelParent(panel_menu, _panel);
	{
		UI::ButtonSprite* btn = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn->SetMode(UI::ButtonMode::RADIO);
		btn->SetString("1"); 
		UI::ButtonSprite* btn1 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn1->SetMode(UI::ButtonMode::RADIO);
		btn1->SetString("2"); 
		UI::ButtonSprite* btn2 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn2->SetMode(UI::ButtonMode::RADIO);
		btn2->SetString("3"); 
		UI::ButtonSprite* btn3 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn3->SetMode(UI::ButtonMode::RADIO);
		btn3->SetString("4"); 
		UI::ButtonSprite* btn4 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn4->SetMode(UI::ButtonMode::RADIO);
		btn4->SetString("5"); 
		UI::ButtonSprite* btn5 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn5->SetMode(UI::ButtonMode::RADIO);
		btn5->SetString("6"); 
		UI::ButtonSprite* btn6 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn6->SetMode(UI::ButtonMode::RADIO);
		btn6->SetString("7");
		UI::ButtonSprite* btn7 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn7->SetMode(UI::ButtonMode::RADIO);
		btn7->SetString("8"); 
		UI::ButtonSprite* btn8 = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btn8->SetMode(UI::ButtonMode::RADIO);
		btn8->SetString("9");
		UI::ButtonSprite* btncj = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btncj->SetMode(UI::ButtonMode::RADIO);
		btncj->SetString("初级");
		UI::ButtonSprite* btnzj = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btnzj->SetMode(UI::ButtonMode::RADIO);
		btnzj->SetString("中级");
		UI::ButtonSprite* btngj = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btngj->SetMode(UI::ButtonMode::RADIO);
		btngj->SetString("高级");
		UI::ButtonSprite* btntj = g_ui->CreateButtonSpriteDefault(
			UI::Manager::ButtonStyle::LONG);
		btntj->SetMode(UI::ButtonMode::RADIO);
		btntj->SetString("特级");


		panel_menu->Add(btn);
		panel_menu->Add(btn1);
		panel_menu->Add(btn2);
		panel_menu->Add(btn3);
		panel_menu->Add(btn4);
		panel_menu->Add(btn5);
		panel_menu->Add(btn6);
		panel_menu->Add(btn7);
		panel_menu->Add(btn8);
		panel_menu->Add(btncj);
		panel_menu->Add(btnzj);
		panel_menu->Add(btngj);
		panel_menu->Add(btntj);
	}
	_panelMenu = panel_menu;

	_create_sudu();
}

void UIGame::Update()
{
	_panel->Update(); 
	std::size_t i = _panelMenu->GetSelectIndex();
	if (i > 8 && i != -1)
	{
		switch (i)
		{
		case 9:
			_remove_num = 20;
			break;
		case 10:
			_remove_num = 35;
			break;
		case 11:
			_remove_num = 50;
			break;
		case 12:
			_remove_num = 65;
			break;
		default:
			break;
		}
		_recreate_sudu();
		_panelMenu->SetSelect(-1);
		return;
	}
	_cur_value = i + 1;
}

void UIGame::Render()
{
	constexpr Position POS_LT = { 20.0, 20.0 };
	constexpr Float LENGTH_GRID = 60;
	constexpr Position SIZE_GRID = toLonger(LENGTH_GRID);
	constexpr Position SIZE_BOARD = SIZE_GRID * 9.0_f;
	constexpr Float WIDTH_GRID_LINE_0 = 4;
	constexpr Float WIDTH_GRID_LINE_1 = 2;
	constexpr float ORDER_BOARD = 0.5f;
	constexpr float ORDER_GRID_LINE_0 = Math::OffsetOrder(ORDER_BOARD, -1);
	constexpr float ORDER_GRID_LINE_1 = Math::OffsetOrder(ORDER_BOARD, -2);



	_coor->SetScale(g_ui->GetScale());
	_coor->SetPosition(POS_LT);

	// 棋盘背景
	g_gfx->SetColor(createColor(0xeeeeeeff));
	g_gfx->SetOrder(ORDER_BOARD);
	g_gfx->RectangleSolid2D({}, SIZE_BOARD);

	// 网格线条（大）
	g_gfx->SetColor(createColor(0x0000aaff));
	g_gfx->SetOrder(ORDER_GRID_LINE_0);
	for (size_t i = 0; i < 4; ++i)
	{
		float y = LENGTH_GRID * 3 * i;
		g_gfx->StrokeLine({ 0 , y }, { LENGTH_GRID * 9, y }, WIDTH_GRID_LINE_0);
	}
	for (size_t i = 0; i < 4; ++i)
	{
		float x = LENGTH_GRID * 3 * i;
		g_gfx->StrokeLine({ x , 0 }, { x, LENGTH_GRID * 9 }, WIDTH_GRID_LINE_0);
	}
	// 网格线条（小）
	g_gfx->SetColor(createColor(0x000077ff));
	g_gfx->SetOrder(ORDER_GRID_LINE_1);
	for (int i = 0; i < 10; ++i)
	{
		float y = LENGTH_GRID * i;
		g_gfx->StrokeLine({0 , y }, { LENGTH_GRID * 9, y }, WIDTH_GRID_LINE_1);
	}
	for (int i = 0; i < 10; ++i)
	{
		float x = LENGTH_GRID * i;
		g_gfx->StrokeLine({ x, 0 }, { x, LENGTH_GRID * 9 }, WIDTH_GRID_LINE_1);
	}

	if (g_input->KeyDown(MouseCode::LEFT))
	{
		Position pos = _coor->WorldToThis(toPosition(g_input->GetCursorPosition()));
		int x = pos[0] / 60.0;
		int y = pos[1] / 60.0;
		for (size_t i = 0; i < _vecNum.size(); ++i)
		{
			if (_vecNum[i].isInit)
				continue;
			if (_vecNum[i].x == x && _vecNum[i].y == y)
			{
				if (_vecNum[i].data == _cur_value)
				{
					_vecNum[i].data = -1;
					break;
				}
				if (_check_vaild({ x, y }, _cur_value))
				{
					_vecNum[i].data = _cur_value;
					break;
				}
			}
		}
	}
	for (size_t i = 0; i < _vecNum.size(); ++i)
	{
		if (_vecNum[i].data != -1)
		{
			_vecNum[i].txt->SetString(std::to_string(_vecNum[i].data));
			_vecNum[i].txt->SetPositionAlign({ float(_vecNum[i].x) * 60 + 30, float(_vecNum[i].y) * 60 + 30 }, Align::CC);
		}
		else
			_vecNum[i].txt->SetString("");
		_vecNum[i].txt->Render();
	}
}

bool UIGame::_check_vaild(Point pt, int value)
{
	int start = 9 * pt[1];
	bool is = false;
	for (int i = start; i < start + 9; ++i)
	{
		if (_vecNum[i].data == value)
		{
			return false;
		}
	}
	for (int i = pt[0]; i < 81; i = i + 9)
	{
		if (_vecNum[i].data == value)
		{
			return false;
		}
	}
	int start_new = pt[0] / 3 * 3 + 9 * (pt[1] / 3 * 3);
	for (int i = start_new; i < start_new + 9 * 2 + 3;)
	{
		if (_vecNum[i].data == value)
		{
			return false;
		}
		if (i == start_new + 2 || i == start_new + 9 * 1 + 2)
		{
			i = i + 7;
		}
		else
			++i;
	}
	return true;
}

void UIGame::_create_sudu()
{
	for (int i = 0; i < 81; ++i)
	{
		numNode num;
		num.data = -1;
		num.x = i % 9;
		num.y = i / 9;
		num.txt = g_factory->CreateTextDefault();
		num.txt->GetCoor()->SetParent(_coor);
		num.txt->SetFontSize(32);
		num.isInit = false;
		_vecNum.push_back(num);
	}
	Random::SetSeed(g_time->GetTimeStamp());
	_create_all_num(_vecNum, Random::Int(1, 9));
	_random_remove(_vecNum, _remove_num);
}

bool UIGame::_create_all_num(std::vector<numNode>& vec, size_t data)
{
	for (size_t i = 0; i < vec.size(); ++i)
	{
		if (_vecNum[i].data == -1)
		{
			for (; data < 10; ++data)
			{
				if (_check_vaild({ vec[i].x, vec[i].y }, data))
				{
					_vecNum[i].data = data;
					_vecNum[i].isInit = true;
					if (_create_all_num(_vecNum))
					{
						return true;
					}
					_vecNum[i].data = -1;
				}
			}
			return false;
		}
	}
	return true;
}

bool UIGame::_random_remove(std::vector<numNode>& vec, int rmnum)
{
	int num = 0;
	while (num < rmnum)
	{
		int rdnum = Random::Int(0, 80);
		if (vec[rdnum].data != -1)
		{
			_vecNum[rdnum].isInit = false;
			_vecNum[rdnum].txt->SetColor(createColor(0x00aa00ff));
			vec[rdnum].data = -1;
			++num;
		}
	}
	return true;
}

void UIGame::_recreate_sudu()
{
	for (size_t i = 0; i < _vecNum.size(); ++i)
	{
		_vecNum[i].data = -1;
		_vecNum[i].txt->SetString("");
		_vecNum[i].txt->SetColor(ColorDef::BLACK);
		_vecNum[i].isInit = false;
	}
	Random::SetSeed(g_time->GetTimeStamp());
	_create_all_num(_vecNum, Random::Int(1, 9));
	_random_remove(_vecNum, _remove_num);
}
