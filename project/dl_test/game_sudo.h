#pragma once

#include "head.h"

class GameSudo : public UI::Scene
{
public:
	GameSudo();

	struct numNode
	{
		int data;
		int x;
		int y;
		gcText txt;
		bool isInit;
	};

	virtual void Update() override;
	virtual void Render() override;
	~GameSudo()
	{
		delete _coor;
	}

	// 检测格子是否有效，可否点击
	bool _check_vaild(Point pt, int value);
	// 创建默认数独列表
	void _create_sudu();
	// 生成数独数据
	bool _create_all_num(std::vector<numNode>& vec, size_t data = 1);
	// 随机删除数独数据
	bool _random_remove(std::vector<numNode>& vec, int rmnum);
	// 清理数独数据
	void _recreate_sudu();
private:
	UI::Panel* _panelMenu;	// 右侧按钮
	UI::Panel* _panelNumber;// 数字按钮

	Coor* _coor;

	std::vector<numNode> _vecNum;
	int _cur_value = -1;

	int _remove_num = 20;
};