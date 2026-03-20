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
	static FileExplorer* Create()
	{
		FileExplorer* ret = new FileExplorer;
		return ret;
	}

	void SetListBox(UI::ListBox* lst)
	{
		if (_lst)
			GetPanel()->Del(_lst);
		GetPanel()->Add(lst);
		_lst = lst;

		File::GetPathContent(_pathCurrent, _vecDir);
		_lst->SetItemData(_vecDir);
	}


	~FileExplorer() {}
private:
	FileExplorer() :
		_lst{ nullptr }
	{
		_pathCurrent = File::PathPublic();
	}

	UI::ListBox* _lst;
	std::string _pathCurrent;
	std::vector<std::string> _vecDir;
};
}

#endif