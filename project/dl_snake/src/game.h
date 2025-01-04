#pragma once
#include "head.h"
constexpr Size MAP_SIZE = { 16,16 };
constexpr Size MAP_NODE_SIZE = { 12,12 };


enum class MapNodeState {
	PASS,
	FOOD,
	BODY
};

class MapNode {
public:
	void SetNodeXy(const PointU& xy) {
		_xy = xy;
	}

	void SetNodeState(MapNodeState s) {
		_state = s;
		switch (_state)
		{
		case MapNodeState::PASS:
			_spr.CancelRef();
			break;
		case MapNodeState::FOOD:
			_spr = g_factory->CreateSpriteDefault(ColorDef::RED);
			_spr->SetQuad({10,10});
			_spr->SetQuad(createQuad(Position{10.0f,10.0f}, false));
			_spr->SetOrder(0.8);
			_spr->AddCoor();
			_spr->GetCoor()->SetPosition(toPosition(_xy * MAP_NODE_SIZE));
			break;
		case MapNodeState::BODY:
			_spr = g_factory->CreateSpriteDefault(ColorDef::YELLOW);
			_spr->SetQuad({ 10,10 });
			_spr->SetQuad(createQuad(Position{ 10.0f,10.0f }, false));
			_spr->SetOrder(0.8);
			_spr->AddCoor();
			_spr->GetCoor()->SetPosition(toPosition(_xy * MAP_NODE_SIZE));
			break;
		default:
			break;
		}
	}

	void RenderNode() {
		if (_spr)
		{
			_spr->Render();
		}
	}
private:
	MapNodeState _state;
	PointU _xy;
	
	gcSprite _spr;

};

class Map {
public:
	void Reset() {
		_vec.resize(MAP_SIZE[0] * MAP_SIZE[1]);
		for (unsigned j = 0; j< MAP_SIZE[1]; ++j)
		{
			for (unsigned i = 0; i < MAP_SIZE[0]; ++i)
			{
				unsigned idx = MAP_SIZE[0] * j + i;
				_vec[idx].SetNodeState(MapNodeState::PASS);
				_vec[idx].SetNodeXy({i,j});
			}
		}
	}

	void CreateFood(const PointU& xy) {
		unsigned idx = MAP_SIZE[0] * xy[1] + xy[0];
		if (idx >= _vec.size())
		{
			log_err("创建food下标越界：x: {},y: {}", xy[0], xy[1]);
			return;
		}

		_vec[idx].SetNodeState(MapNodeState::FOOD);
	}

	void RenderMap() {
		for (size_t i = 0; i < _vec.size(); ++i)
		{
			_vec[i].RenderNode();
		}
	}

private:
	std::vector<MapNode> _vec;
};

class Game{

public:
	Game() {
		Random::SetSeed(0);
		_sprBg = g_factory->CreateSpriteDefault(ColorDef::GREEN);
		_txtFps = g_factory->CreateTextDefault();
		
		_map.Reset();
		_map.CreateFood({
			Random::Uint(0, MAP_SIZE[0] - 1) ,
			Random::Uint(0, MAP_SIZE[1] - 1)
			});
	}

	void Update() {
		_sprBg->SetQuad(createQuad(g_system->GetWindowSize(), false));
		_sprBg->SetOrder(0.9);
		_sprBg->Render();

		_txtFps->SetString(std::to_string(g_time->GetFPS()));
		_txtFps->GetCoor()->SetPosition({ 200, 200 });
		_txtFps->SetOrder(0.5);
		_txtFps->Render();

		_map.RenderMap();

	}

private:
	gcSprite _sprBg;
	gcText _txtFps;
	Map _map;
};