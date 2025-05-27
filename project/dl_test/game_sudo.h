#pragma once

#include "head.h"

class GameSudo : public UI::Scene
{
public:
	GameSudo();

	virtual void Update() override;
	virtual void Render() override;
	
	~GameSudo()
	{
		delete _coor;
	}

	void CreateSudo(int remove_num);
	bool CheckVaild(int x, int y, int val);
	void RefreshUI();
	bool IsInRange(int x, int y);

	Point Pos2Xy(const Position& pos);
private:
	UI::Panel* _panelMenu;	// 右侧按钮
	UI::Panel* _panelNumber;// 数字按钮

	Coor* _coor;
	UI::Text* _uiTxt;	// 右侧信息
	gcText _txtMouse;
	UI::ButtonSprite* _btnBack;
	size_t _countErr;

	struct NumberNode
	{
		int _number;
		bool _bFixed;
		gcText _txt;
	};

	Array2<NumberNode, 9, 9> _vecNum;

	int _diff;	// 难度
	int _curNumber;			// 当前选择数字
	time_t _tStart;		// 开始局时
	int _gameState;			// 状态 0.未开始 1.进行中 2.完成

	void _update_time();
};