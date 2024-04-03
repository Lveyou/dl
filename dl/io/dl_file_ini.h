/**
* @file		dl_file_ini.h
* @brief	ini文件操作相关
*
*
* @version	1.0
* @author	yh
* @date		24-04-02
*
* @note		
*/
#pragma once
#include "dl_file.h"
#include "base/dl_string.h"

namespace dl
{


struct FileIniLine
{
	enum Type
	{
		VALUE = 0,
		COMMENT,
		BLANK
	};
	Type _vtype;
	std::string value;

	FileIniLine()
		: _vtype{ VALUE }
	{
	}
};

class FileIniSection
{
	friend class FileIni;
public:
	bool Set(std::string_view key, std::string_view value)
	{
		std::string str{ key };
		auto iter = _mapKeyIndex.find(str);
		if (iter == _mapKeyIndex.end())
			_mapKeyIndex[str] = _mapData.size();
		FileIniLine sec;
		sec.value = std::string{ value };
		_mapData[iter->second] = sec;
		return true;
	}

	bool Add(std::string_view key, std::string_view value)
	{
		auto iter = _mapKeyIndex.find(std::string{ key });
		if (iter != _mapKeyIndex.end())
		{
			log_err("已存在");
			return false;
		}
		FileIniLine sec;
		sec.value = std::string{ value };
		_mapData[iter->second] = sec;
		return true;
	}

	bool Del(std::string_view key)
	{
		auto iter0 = _mapKeyIndex.find(std::string{ key });
		if (iter0 == _mapKeyIndex.end())
		{
			log_err("要删除的值不存在");
			return false;
		}
		auto iter1 = _mapData.find(iter0->second);
		if (iter1 == _mapData.end())
		{
			log_err("要删除的值不存在");
			return false;
		}
		_mapData.erase(iter1);
		_mapKeyIndex.erase(iter0);
		return true;
	}

	bool Get(std::string_view key, FileIniLine& ret)
	{
		auto iter0 = _mapKeyIndex.find(std::string{ key });
		if (iter0 == _mapKeyIndex.end())
		{
			log_err("查找的键不存在");
			return false;
		}
		auto iter1 = _mapData.find(iter0->second);
		if (iter1 == _mapData.end())
		{
			log_err("查找的键不存在");
			return false;
		}
		ret = iter1->second;
		return true;
	}
private:
	std::unordered_map<int, FileIniLine> _mapData;
	std::unordered_map<std::string, int> _mapKeyIndex;
};

class FileIni
{
public:
	bool Open(std::string_view path_name) 
	{
		std::string txt = dl::File::GetString(path_name);
		if (txt.empty())
		{
			log_err("文件加载失败：{}", path_name);
			return false;
		}
		std::string filter{ ";" };
		// 先添加一个空section
		FileIniSection cur_sec;
		std::string cur_key;
		std::string last_key;
		std::vector<std::string> all_line =
			dl::String::Split(txt, '\n');
		for (std::string& line : all_line)
		{
			FileIniLine iline;
			if (dl::String::IsBlank(line))
				iline._vtype = FileIniLine::BLANK;
			else if (line[0] == ';')
				iline._vtype = FileIniLine::COMMENT;
			else if (line[0] == '[')
				cur_key = dl::Sub::Range(line,'[', ']');
			else
				iline._vtype = FileIniLine::VALUE;
			iline.value = line;
			if (!cur_key.empty() && cur_key != last_key)
			{
				_mapSection[last_key] = cur_sec;
				cur_sec._mapData.clear();
			}
			cur_sec._mapData[cur_sec._mapData.size()] = iline;
			last_key = cur_key;
		}
		return true;
	}

	bool Save(std::string_view path_name) 
	{
		std::string data;
		for (auto& [name, sec] : _mapSection)
		{
			for (auto& [i, line] : sec._mapData)
			{
				data += line.value;
				data += '\n';
			}
		}
		dl::File::SaveString(data, path_name);
	}

	bool Read(std::vector<FileIniSection>& vec_sec, std::string_view path_name)
	{
		if (!Open(path_name))
		{
			log_err("文件解析失败：{}", path_name);
			return false;
		}
		for (auto& iter : _mapSection)
		{
			vec_sec.push_back(iter.second);
		}
		return true;
	}


	bool DelSection(std::string_view key)
	{
		auto iter = _mapSection.find(std::string{ key });
		if (iter == _mapSection.end())
		{
			log_err("删除键不存在");
			return false;
		}
		_mapSection.erase(iter);
		return true;
	}

	FileIniSection& AddSection(std::string_view name)
	{
		auto iter = _mapSection.find(std::string{ name });
		if (iter != _mapSection.end())
		{
			log_err("已存在");
			return iter->second;
		}
		FileIniSection sec;
		iter->second = sec;
		return iter->second;
	}

	FileIniSection& GetSection(std::string_view key)
	{
		auto iter = _mapSection.find(std::string{ key });
		if (iter == _mapSection.end())
			return _secNull;
		return iter->second;
	}

private:
	std::unordered_map<std::string, FileIniSection> _mapSection;
	FileIniSection _secNull;
};


}