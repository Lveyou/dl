#pragma once

#include <dl_ui.h>
#include <dl_type.h>
using namespace dl;

class UISprite : public UI::Scene
{
public:
	UISprite();
	~UISprite();

	virtual void Update() override;

private:
	UI::Panel *_panelMenu;

	UI::Panel *_panelBase;
	gcSprite _sprPanda;

	UI::Panel *_panelLink;

	UI::Panel *_panelPerformance;
	struct Ball
	{
		gcSprite _spr;
		Position _v;
	};
	std::vector<Ball> _vecBall;

	struct MapNode
	{
		gcSprite _spr;
	};
	Coor* _coorTileMap;
	Vector2<MapNode> _tileMap;
	UI::Text* _txtTileMap;

	void _init_tile_map();
	void _update_base();
	void _udpate_link()
	{
		// SetVisibleOnly(_panelLink);
	}
	void _update_performance();
	void _update_tile();

	void _add_test();
	void _del_test()
	{
		_vecBall.resize(std::min(_vecBall.size(), (size_t)1000));
	}
};