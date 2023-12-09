#include "dl_ui_edit_box.h"

#include "ui/dl_ui_manager.h"

namespace dl::UI
{

void EditBox::_init()
{
	_txt = g_factory->CreateTextDefault();

	_panel->SetAutoRun(false);
	_panel->SetAutoCoor(false);
	_txt->GetCoor()->SetParent(_panel->GetCoor());
		
	SetOrder(Z_DEFAULT_UI);

	_colTip = ColorDef::GRAY;
	_strTip = "在这里输入内容……";
}

void EditBox::_on_char(char32_t ch)
{
	log_test0(CodeCvt::Utf32ToUtf8(std::u32string{ ch }));
	_str.push_back(ch);
	_refresh_txt();
}

void EditBox::SetFocus(bool focus)
{
	if (focus)
	{
		if (g_ui->GetFocusEditBox() != this)
		{
			g_ui->SetFocusEditBox(this);
			_panel->SetSelectAll(true);
			_refresh_txt();
		}
	}
	else
	{
		if (g_ui->GetFocusEditBox() == this)
		{
			g_ui->SetFocusEditBox(nullptr);
			_panel->SetSelectAll(false);
			//_bLoseFocus = true;
			_refresh_txt();
		}
	}
}

bool EditBox::IsFocus()
{
	return g_ui->GetFocusEditBox() == this;
}

void EditBox::_on_backspace()
{
	if (_str.empty())
		return;
	_str.pop_back();
	_refresh_txt();
}

void EditBox::SetSingleLine(bool single_line)
{
	if (_bSingleLine == single_line)
		return;
	if (single_line)
	{
		if (Any::Equal(_str, '\n'))
		{
			log_warn("多行输入框变为单行，存在换行符！");
		}
	}
	else
	{
		
	}
}

}

