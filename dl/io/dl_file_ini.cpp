#include "dl_file_ini.h"

bool dl::FileIniSectionNode::Set(std::string_view key, std::string_view value)
{
	std::string str{ key };
	FileIniLine sec;
	sec.value = std::string{ value };
	sec.key = std::string{ key };
	auto iter = _mapKeyIndex.find(str);
	if (iter == _mapKeyIndex.end())
	{
		_vecData.push_back(sec);
		_mapKeyIndex[str] = _vecData.size();
	}
	else
		_vecData[iter->second - 1] = sec;
	return true;
}

bool dl::FileIniSectionNode::Add(std::string_view key, std::string_view value)
{
	std::string str{ key };
	auto iter = _mapKeyIndex.find(str);
	if (iter != _mapKeyIndex.end())
	{
		log_err("已存在");
		return false;
	}
	FileIniLine sec;
	sec.value = std::string{ value };
	sec.key = str;
	_vecData.push_back(sec);
	_mapKeyIndex[str] = _vecData.size();
	return true;
}

bool dl::FileIniSectionNode::Del(std::string_view key)
{
	auto iter0 = _mapKeyIndex.find(std::string{ key });
	if (iter0 == _mapKeyIndex.end())
	{
		log_err("要删除的值不存在");
		return false;
	}
	if (iter0->second > _vecData.size())
	{
		log_err("要删除的值不存在");
		return false;
	}
	_vecData.erase(_vecData.begin() + (iter0->second - 1));
	_mapKeyIndex.erase(iter0);
	return true;
}

bool dl::FileIniSectionNode::Get(std::string_view key, FileIniLine& ret)
{
	auto iter0 = _mapKeyIndex.find(std::string{ key });
	if (iter0 == _mapKeyIndex.end())
	{
		log_err("查找的键不存在");
		return false;
	}
	size_t size = _vecData.size();
	if (size < iter0->second)
	{
		log_err("查找的键不存在");
		return false;
	}
	ret = _vecData[iter0->second - 1];
	return true;
}

dl::FileIniSection::FileIniSection()
{

}

void dl::FileIniSection::Set(std::string_view key, std::string_view value)
{
	size_t idx = _allSectionNode.back();
	_ini->_allSection[idx].Set(key, value);
}

void dl::FileIniSection::Add(std::string_view key, std::string_view value)
{
	size_t idx = _allSectionNode.back();
	_ini->_allSection[idx].Add(key, value);
}

bool dl::FileIniSection::Del(std::string_view key)
{
	for (auto i : _allSectionNode)
	{
		if (_ini->_allSection[i].Del(key))
			return true;
	}
	return false;
}

std::string dl::FileIniSection::Get(std::string_view key)
{
	FileIniLine ret;
	for (auto i : _allSectionNode)
	{
		if (_ini->_allSection[i].Get(key, ret))
			return ret.value;
	}
}

dl::FileIni::FileIni()
	:_secNull{nullptr}
{

}

bool dl::FileIni::Open(std::string_view path_name)
{
	auto fun_add_sec = [&](FileIniSectionNode& sec_node, const std::string& str)
	{
		_allSection.push_back(sec_node);
		sec_node._vecData.clear();
		sec_node._mapKeyIndex.clear();
		auto iter = _mapSection.find(str);
		if (iter != _mapSection.end())
		{
			iter->second._allSectionNode.push_back(_allSection.size());
		}
		else
		{
			FileIniSection sec{ this };
			_mapSection[str] = sec;
			_mapSection[str]._allSectionNode.push_back(_allSection.size());
		}
	};

	std::string txt = dl::File::GetString(path_name);
	if (txt.empty())
	{
		log_err("文件加载失败：{}", path_name);
		return false;
	}
	std::string filter{ ";" };
	// 先添加一个空section
	FileIniSectionNode cur_sec;
	size_t i = 0;
	std::string cur_key;
	std::string last_key;
	std::vector<std::string> all_line =
		dl::String::Split(txt, '\n');
	for (std::string& line : all_line)
	{
		FileIniLine iline;
		std::vector<std::string> one_line;
		if (dl::String::IsBlank(line))
			iline._vtype = FileIniLine::BLANK;
		else if (line[0] == ';')
			iline._vtype = FileIniLine::COMMENT;
		else if (line[0] == '[')
		{
			cur_key = dl::Sub::Range(line, '[', ']');
			iline._vtype = FileIniLine::SECTION;
		}
		else
		{
			iline._vtype = FileIniLine::VALUE;
			one_line = dl::String::Split(line, '=');
			if (one_line.size() >= 2)
				line = one_line[1];
			else
				line = "";
			iline.key = one_line[0];
		}
		iline.value = line;
		if (cur_key != last_key)
			fun_add_sec(cur_sec, cur_key);
		cur_sec._vecData.push_back(iline);
		if (iline._vtype == FileIniLine::VALUE && one_line.size() > 0)
		{
			cur_sec._mapKeyIndex[one_line[0]] = cur_sec._vecData.size();
		}
		else
			cur_sec._mapKeyIndex[line] = cur_sec._vecData.size();
		last_key = cur_key;
		i++;
		if (i == all_line.size())
			fun_add_sec(cur_sec, cur_key);
	}
	return true;
}

bool dl::FileIni::Save(std::string_view path_name)
{
	std::string data;
	for (auto& sec : _allSection)
	{
		for (auto& iter : sec._vecData)
		{
			if (iter._vtype == FileIniLine::BLANK)
			{
				data += '\n';
				continue;
			}
			else if (iter._vtype == FileIniLine::COMMENT
				|| iter._vtype == FileIniLine::SECTION)
			{
				data += fmt::format("{}\n", iter.value);
				continue;
			}
			data += fmt::format("{}={}\n", iter.key, iter.value);
			continue;
		}
	}
	return dl::File::SaveString(data, path_name);
}

bool dl::FileIni::Read(std::vector<FileIniSectionNode>& vec_sec, std::string_view path_name)
{
	if (!Open(path_name))
	{
		log_err("文件解析失败：{}", path_name);
		return false;
	}
	for (auto& iter : _allSection)
	{
		vec_sec.push_back(iter);
	}
	return true;
}

bool dl::FileIni::DelSection(std::string_view key)
{
	auto iter = _mapSection.find(std::string{ key });
	if (iter == _mapSection.end())
	{
		log_err("删除键不存在");
		return false;
	}
	for (size_t i : iter->second._allSectionNode)
	{
		if (i > _allSection.size())
			continue;
		iter->second._allSectionNode.erase(iter->second._allSectionNode.begin() + (i - 1));
	}
	_mapSection.erase(iter);
 	return true;
}

dl::FileIniSection& dl::FileIni::AddSection(std::string_view name)
{
	std::string str{ name };
	auto iter = _mapSection.find(str);
	if (iter != _mapSection.end())
	{
		log_err("已存在");
		return iter->second;
	}
	FileIniSection sec{ this };
	_mapSection[str] = sec;
	return iter->second;
}

dl::FileIniSection& dl::FileIni::GetSection(std::string_view key)
{
	auto iter = _mapSection.find(std::string{ key });
	if (iter == _mapSection.end())
		return _secNull;
	return iter->second;
}
