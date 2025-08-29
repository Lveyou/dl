/**
* @file		dl_animation_info.h
* @brief	帧动画配置
*
*
* @version	1.0
* @author	lveyou
* @date		25-08-29
*
* @note		
*/
#pragma once

#include "dl_type.h"
#include "io/dl_json.h"


namespace dl
{
	constexpr unsigned ANIMATION_FTIME = 125;

	//! 动画信息
	struct AnimationInfo
	{
		struct Node
		{
			unsigned _beg = 0;
			unsigned _skip = 0;
			unsigned _ftime = ANIMATION_FTIME;
			unsigned _dir = 1;
		};
		std::string _format = "{}_{}";
		unsigned _skip = 0;
		unsigned _ftime = ANIMATION_FTIME;
		unsigned _dir = 1;
		std::unordered_map<std::string, Node> _allAni;
	};

	inline void to_json(json& j, const AnimationInfo& info)
	{
		j = json{
			{"format", info._format},
			{"skip", info._skip},
			{"ftime", info._ftime},
			{"dir", info._dir},
		};
		json j_ani = {};
		for (auto& iter : info._allAni)
		{
			AnimationInfo::Node node = iter.second;
			json j_node;
			j_node["name"] = iter.first;
			j_node["beg"] = node._beg;
			j_node["skip"] = node._skip;
			j_node["ftime"] = node._ftime;
			j_node["dir"] = node._dir;
			j_ani.push_back(j_node);
		}
		j["ani"] = j_ani;
	}
	inline void from_json(const json& j, AnimationInfo& info)
	{
		Json::DisableLog l;
		Json::Get(j, "format", info._format);
		Json::Get(j, "skip", info._skip);
		Json::Get(j, "ftime", info._ftime);
		Json::Get(j, "dir", info._dir);
		json j_ani;
		Json::Get(j, "ani", j_ani);
		for (auto& iter : j_ani)
		{
			std::string name;
			AnimationInfo::Node node;
			Json::Get(j, "name", name);
			Json::Get(j, "beg", node._beg);
			if (!Json::Get(j, "skip", node._skip))
				node._skip = info._skip;
			if (!Json::Get(j, "ftime", node._ftime))
				node._ftime = info._ftime;
			if (!Json::Get(j, "dir", node._dir))
				node._dir = info._dir;
			auto iter = info._allAni.find(name);
			if (iter != info._allAni.end())
			{
				log_warn("子动画名重复，将覆盖：{}", name);
			}
			info._allAni[name] = node;
		}
	}
}
