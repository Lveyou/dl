/**
* @file		dl_tool_ruler.h
* @brief	尺子，单位像素
*
*
* @version	1.0
* @author	lveyou
* @date		22-03-04
*
* @note		按下ctrl开始
*/
#pragma once

namespace dl::Tool
{
//! 尺子工具，用于测量像素长度
class Ruler
{
public:
	/**
	* @brief 构造
	* @note 使用0号字体
	*/
	static Ruler* Create()
	{
		Ruler* ret = new Ruler;
		return ret;
	}
	
	void Update(const LogicType& lt)
	{
		if (lt.IsUpdate())
		{
			_bRender = false;
			if (g_input->KeyState(KeyCode::LEFT_CONTROL))
			{
				Point xy_mouse = g_input->GetCursorPosition();
				if (_xy0[0] < 0)
				{
					_xy0 = xy_mouse;
				}
				else
				{
					_bRender = true;

					_txt[0]->SetString(format("({})", toString(_xy0)));
					_txt[1]->SetString(format("({})", toString(xy_mouse)));

					Point xy_dt = xy_mouse - _xy0;
					_txt[2]->SetString(format("dx: {} dy: {}", xy_dt[0], xy_dt[1]));
					_txt[3]->SetString(format("dis: {}", (unsigned)sqrt(Math::DisPow2(xy_dt))));

					Vector2 size0 = toVector2(_txt[0]->GetSize());
					Vector2 size1 = toVector2(_txt[1]->GetSize());
					Vector2 size3 = toVector2(_txt[3]->GetSize());

					Point xy_center = (_xy0 + xy_mouse) / 2;
					_txt[0]->SetPositionAlign(toVector2(_xy0), Align::Horizontal::RIGHT, Align::Vertical::BUTTOM);
					_txt[1]->SetPositionAlign(toVector2(xy_mouse));
					_txt[2]->SetPositionAlign(toVector2(xy_center), Align::Vertical::BUTTOM);
					_txt[3]->SetPositionAlign(toVector2(xy_center), Align::Horizontal::RIGHT);
						
					_spr->SetQuad(createQuad(toVector2(_xy0), toVector2(xy_mouse), 2));
						
				}
			}
			else
			{
				_xy0 = { -1, -1 };
			}
		}

		if (_bRender && lt.IsRender())
		{
			_spr->Render();
			for (auto& iter : _txt)
			{
				iter->Render();
			}
		}
			
	}

	~Ruler()
	{
	}
private:
	Ruler() :
		_xy0{ -1, -1 },
		_bRender{ false }
	{
		_spr = g_factory->CreateSpriteDefault(ColorDef::RED);

		for (auto& iter : _txt)
		{
			iter = g_factory->CreateText(0, 16, ColorDef::GREEN);
			iter->SetBackground(true);
		}
	}


	gcSprite _spr;
	array<gcText, 4> _txt;//2为dx,dy 3为dis
	Point _xy0;
	bool _bRender;
};

}
