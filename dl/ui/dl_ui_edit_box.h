/**
* @file		dl_ui_edit_box.h
* @brief	UI之输入框
*
*
* @version	1.0
* @author	lveyou
* @date		23-12-06
*
* @note		
*/
#pragma once

#include "dl_component.h"
#include "ui/dl_ui_background.h"
#include "ui/dl_ui_panel.h"
#include "ui/dl_ui_color.h"

namespace dl::UI
{
//! ui输入框
class EditBox
{
public:
	//! 过滤字符
	class Filter
	{
	public:
		bool _number = true;
		bool _letter = true;
		bool _symbol = true;
		bool _endl = false;
		bool _space = true;
		bool _tab = false;
		bool _other = true;
	};

	/**
	* @brief 创建列表框
	*/
	static EditBox* Create(Panel* panel)
	{
		EditBox* ret = new EditBox;
		ret->_panel = panel;
		ret->_init();
		ret->_refresh_txt();
		return ret;
	}

	void SetFocus(bool focus);

	bool IsFocus();

	void Update()
	{
		_panel->Update();
		if (g_input->KeyDown(MouseCode::LEFT))
		{// 输入框都是按下就响应
			bool focus = IsPickup();
			SetFocus(focus);
		}
	}

	void Render()
	{
		_panel->Render();
		_txt->Render();
	}

	bool IsPickup()
	{
		return _panel->IsPickup();
	}
		
	//! 设置绘制顺序
	void SetOrder(float order)
	{
		_panel->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
	}

	void SetSingleLine(bool single_line);

	void SetColor(const std::vector<Color>& mul_col)
	{
		_col.Set(mul_col);
		_refresh_txt();
	}
	Coor* GetCoor() { return _panel->GetCoor(); }

	Components* GetCpt() { return &_cpt; }

	void _on_char(char32_t ch);
	void _on_backspace();// 退格

	~EditBox()
	{
	}
private:
	EditBox() :
		_cpt{ this },
		_bSingleLine{ true }
	{
		_init_cpt();
	}

	Panel* _panel;
	gcText _txt;

	std::u32string _str;
	std::string _strTip;// 为空时显示的文本
	bool _bSingleLine;
	ColorSet _col;
	Color _colTip;

	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Update _cptUpdate;
	Cpt::Render _cptRender;
	Cpt::GetCoor _cptGetCoor;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; }

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&EditBox::_delete_this, this);
		_cptSetOrder = std::bind(&EditBox::SetOrder, this, std::placeholders::_1);
		_cptUpdate = std::bind(&EditBox::Update, this);
		_cptRender = std::bind(&EditBox::Render, this);
		_cptGetCoor = std::bind(&EditBox::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptUpdate);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor);

		_cpt.PushBack(&_cptElemData);
	}

	void _init();

	void _refresh_txt()
	{
		bool focus = IsFocus();
		if (_str.empty() && !focus)
		{
			_txt->SetColor(_colTip);
			_txt->SetString(_strTip);
			return;
		}
		_txt->SetColor(focus ? _col[2] : _col[0]);
		_txt->SetString(CodeCvt::Utf32ToUtf8(_str));
	}
};
}
