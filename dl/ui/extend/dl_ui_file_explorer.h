/**
* @file		dl_ui_file_explorer.h
* @brief	UI之文件浏览器
*
*
* @version	1.0
* @author	lveyou
* @date		26-03-20
*
* @note		
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "misc/dl_component_use.h"
#include "ui/dl_ui_background.h"
#include "ui/dl_ui_panel.h"

namespace dl::UI
{
//! ui文件浏览器
class FileExplorer : public Window
{
public:

	/**
	* @brief 创建窗口
	* @param[in] panel 元素模板
	*/
	static FileExplorer* Create(UI::Text* txt_path, UI::ListBox* lst)
	{
		FileExplorer* ret = new FileExplorer;
		ret->_txtPath = txt_path;
		ret->_lst = lst;
		ret->_init();
		return ret;
	}

	void Refresh()
	{
		//
		_txtPath->SetString(_pathCurrent);
		//
		_vecDir.clear();
		_vecDir.push_back("../");
		File::GetPathContent(_pathCurrent, _vecDir);
		for (auto& iter : _vecDir)
		{
			iter = String::ErasePath(iter, _pathCurrent);
		}
		_lst->SetItemData(_vecDir);
	}

	virtual void Update() override
	{
		Window::Update();

		Value v = _lst->GetSelectClickDouble();
		if (v)
		{
			std::string path = v.ToString();
			if (path.empty())
				;
			else if (path == "../")
			{
				_pathCurrent = File::GetParentPath(_pathCurrent);
				Refresh();
			}
			else if(path.back() == '/')
			{
				_pathCurrent += path;
				Refresh();
			}
		}
	}

	~FileExplorer() {}
private:
	FileExplorer() :
		_lst{ nullptr }
	{
		_pathCurrent = File::PathPublic();
	}
	UI::Text* _txtPath;
	UI::ListBox* _lst;
	std::string _pathCurrent;
	std::vector<std::string> _vecDir;

	void _init()
	{
		_panel->Add(_txtPath);
		_panel->Add(_lst);

		Refresh();
	}
};
}

#endif