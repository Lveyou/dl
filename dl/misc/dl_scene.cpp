#include "dl_scene.h"
#include "ui/dl_ui_manager.h"

namespace dl
{

	Scene::~Scene()
	{
		for (auto& iter : _allPanel)
		{
			g_ui->DeletePanel(iter.second);
		}
	}

	dl::UI::Panel* Scene::CreatePanel(std::string_view name)
	{
		auto iter = _allPanel.find(std::string{ name });
		if (iter != _allPanel.end())
		{
			log_warn("Panel已存在：{}", name);
			return iter->second;
		}
		UI::Panel* ret = g_ui->CreatePanel();
		ret->SetAutoRun(false);
		_allPanel[std::string{ name }] = ret;
		return ret;
	}

	void Scene::_update()
	{
		for (auto& iter : _allPanel)
		{
			iter.second->Update();
		}
		Update();
	}

	void Scene::_render()
	{
		for (auto& iter : _allPanel)
		{
			iter.second->Render();
		}
		Render();
	}

}

