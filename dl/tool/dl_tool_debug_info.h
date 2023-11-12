/**
* @file		DND.ToolShowFps.ixx
* @brief	显示FPS等信息
*
*
* @version	1.0
* @author	lveyou
* @date		21-12-24
*
*/

export module DND.Tool.ShowFps;

import DND.Std;
import DND.Type;
import DND.Text;
import DND.Time;
import DND.System;
import DND.Color;
import DND.Factory;
import DND.Input;
import DND.UI;
import DND.String;
import DND.Camera;

export namespace dnd::Tool
{
class ShowFps
{
public:
	/**
		* @brief 构造
		* @note 使用0号字体
	*/
	static ShowFps* Create()
	{
		ShowFps* ret = new ShowFps;
		ret->_txt = g_factory->CreateText(0, 16, ColorDef::GREEN);
		ret->_txt->SetBackground(true);
		ret->_txt->SetFormat(true);

		return ret;
	}

	gcText GetText() 
	{
		return _txt;
	}

	void Render(string_view str = "")
	{
		const RenderInfo2D ri_2d = g_system->GetRenderInfo2D();
		const RenderInfo3D ri_3d = g_system->GetRenderInfo3D();

		string str_all = format(
			"fps:[t_4][c_yellow]{}[c]\n"
			"dc2d:[t_4][c_yellow]{}+{}[c]\n"
			"spr:[t_4][c_yellow]{}+{}[c]\n"
			"order:[t_4][c_yellow]{}[c]\n"
			"dc3d:[t_4][c_yellow]{}[c]\n"
			"actor:[t_4][c_yellow]{}[c]\n"
			"light:[t_4][c_yellow]{}, {}, {}[c]\n"
			"size:[t_4][c_yellow]{}[c]\n"
			"mouse:[t_4][c_yellow]{}[c]\n"
			"camera:[t_4][c_yellow]{}[c]",
			g_time->GetFPS(),
			ri_2d._numDrawCall, ri_2d._numDrawCallTranslucent,
			ri_2d._numSprite, ri_2d._numSpriteTranslucent,
			g_ui->GetOrderPickup(),
			ri_3d._numDrawCall,
			ri_3d._numActor,
			ri_3d._numLightDir, ri_3d._numLightDot, ri_3d._numLightSpot,
			toString(g_system->GetWindowSize()),
			toString(g_input->GetCursorPosition()),
			toString(g_factory->GetCamera()->GetPosition()));

		if (!str.empty())
		{
			str_all += "\n";
			str_all += str;
		}

		_txt->SetString(str_all);
		_txt->Render();
	}
private:
	gcText _txt;
};

}
