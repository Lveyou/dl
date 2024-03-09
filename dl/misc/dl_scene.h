/**
* @file		dl_scene.h
* @brief	场景
*
*
* @version	1.0
* @author	lveyou
* @date		24-03-09
*
* @note		ui或逻辑的组织调用。可单独使用
*/
#pragma once
#include <unordered_map>
#include <string>

#include "io/dl_log.h"
#include "base/dl_range_any.h"

namespace dl
{

namespace UI
{
	class Panel;
}
//! 场景
class Scene
{
	friend class SceneManager;
public:
	Scene() :
		_name{ "not_call_add" }
	{}
	virtual ~Scene();
	virtual void Update() {};
	virtual void Render() {};

	//! 创建的Panel会标记为不自动运行，由Scene控制
	UI::Panel* CreatePanel(std::string_view name);
	//! 返回设定的名字（添加到场景管理器时设置）
	std::string GetName() { return _name; }

	void _update();
	void _render();
private:
	std::unordered_map<std::string, UI::Panel*> _allPanel;
	std::string _name;
};

//! 场景
class SceneManager
{
public:
	/**
	* @brief 添加场景
	* @param[in] name 场景名字
	* @param[in] scene 场景
	* @note 同一个名字唯一，将会删除旧的
	*/
	void Add(std::string_view name, Scene* scene)
	{
		scene->_name = std::string{ name };
		_vecSceneAdd[std::string{ name }] = scene;
	}
	/**
	* @brief 删除场景
	* @param[in] name 场景名字
	*/
	void Del(std::string_view name)
	{
		if (Any::Equal(_vecSceneDelete, name))
		{
			log_err("重复删除Scene：{}", name);
			return;
		}
		_vecSceneDelete.push_back(std::string{ name });
	}
	void _update_pre()
	{
		// 处理上一帧的删除
		for (auto& name : _vecSceneDelete)
		{
			auto iter = _allScene.find(name);
			if (iter == _allScene.end())
			{
				log_err("移除时未找到Scene：{}", name);
				return;
			}
			delete iter->second;
			_allScene.erase(iter);
		}
		_vecSceneDelete.clear();

		// 处理上一帧的添加
		for (auto& [name, scene] : _vecSceneAdd)
		{
			// 不存在，直接添加
			auto iter = _allScene.find(name);
			if (iter == _allScene.end())
			{
				_allScene.insert({ name, scene });
				continue;
			}
			if (iter->second == scene)
			{
				log_warn("场景重复添加：{}", name);
				continue;
			}
			iter->second = scene;
		}
		_vecSceneAdd.clear();
	}

	void _update()
	{
		for (auto& iter : _allScene)
			iter.second->_update();
	}
	void _render()
	{
		for (auto& iter : _allScene)
			iter.second->_render();
	}

	~SceneManager()
	{
		for (auto& iter : _allScene)
		{
			delete iter.second;
		}
	}
private:
	std::unordered_map<std::string, Scene*> _allScene;
	// 添加与移除均需在末尾处理
	std::unordered_map<std::string, Scene*> _vecSceneAdd;
	std::vector<std::string> _vecSceneDelete;

};

extern SceneManager* g_scene;
}
