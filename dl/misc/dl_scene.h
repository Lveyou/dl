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

namespace dl
{

//! 场景
class Scene
{
public:
	virtual ~Scene() {};
	virtual void Update() = 0;
	virtual void Render() {};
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
		std::string str{ name };
		auto iter = _allScene.find(str);
		if (iter == _allScene.end())
		{
			_allScene.insert({ str, scene });
			return;
		}
		if (iter->second == scene)
		{
			log_warn("场景重复添加：{}", name);
			return;
		}
		iter->second = scene;
	}
	/**
	* @brief 删除场景
	* @param[in] name 场景名字
	*/
	void Del(std::string_view name)
	{
		auto iter = _allScene.find(std::string{ name });
		if (iter == _allScene.end())
		{
			log_err("移除时未找到Scene：{}", name);
			return;
		}
		delete iter->second;
		_allScene.erase(iter);
	}

	void _update()
	{
		for (auto& iter : _allScene)
			iter.second->Update();
	}
	void _render()
	{
		for (auto& iter : _allScene)
			iter.second->Render();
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

};

extern SceneManager* g_scene;
}
