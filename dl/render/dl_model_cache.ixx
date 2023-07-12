/**
* @file		dl_model_cache.h
* @brief	用于保存模型文件信息，检查修改，加快加载
*
*
* @version	1.0
* @author	lveyou
* @date		22-04-21
*/
#pragma once


namespace dl
{
//版本，不同则重新生成（修改ModelObject代码也需要更新）
constexpr uint32_t VERSION_MODEL_CACHE = 0;

//模型缓存文件
class ModelCache
{
public:
	struct Node
	{
		uint32_t _crc32;//文件效验值
		vector<string> _allSub;//子模型缓存路径
		void Load(StreamInput& s)
		{
			s.Read(&_crc32);
			s.Read(&_allSub);
		}
		void Save(StreamOutput& s)
		{
			s.Write(&_crc32);
			s.Write(&_allSub);
		}
	};
	Node* Get(string_view path_name)
	{
		auto iter = _allModel.find(string{ path_name });
		if (iter == _allModel.end())
			return nullptr;
		return &iter->second;
	}
	Node* Add(string_view path_name)
	{
		auto p = _allModel.insert(make_pair(path_name, Node()));
		if (p.second)
		{
			return &p.first->second;
		}
		return nullptr;
	}
	void Load(string_view path_name)
	{
		StreamInput s;
		if (!s.LoadFromFile(path_name))
			return;

		uint32_t version;
		s.Read(&version);
		if (version != VERSION_MODEL_CACHE)
			return;

		size_t size;
		s.Read64(&size);
		for (size_t i = 0; i < size; ++i)
		{
			string name;
			Node node;
			s.Read(&name);
			node.Load(s);
			_allModel[name] = node;
		}
	}
	void Save(string_view path_name)
	{
		StreamOutput s;

		s.Write(&VERSION_MODEL_CACHE);

		size_t size = _allModel.size();
		s.Write64(&size);
		for (auto& iter : _allModel)
		{
			s.Write(&iter.first);
			iter.second.Save(s);
		}

		s.Save(path_name);
	}
private:
	//所有模型 文件名 -> node
	unordered_map<string, Node> _allModel;
};

}