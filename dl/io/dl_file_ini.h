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

#include <map>
#include <unordered_map>

#include "base/dl_string.h"

namespace dl
{
struct FileIniLine
{
	enum class Type
	{
		VALUE,
		COMMENT,
		SECTION,
		BLANK
	};
	Type _vtype;
	std::string value;
	std::string key;
};

class FileIniSectionNode
{
	friend class FileIni;
public:
	//! 覆盖
	bool Set(std::string_view key, std::string_view value);
	//! 存在则失败
	bool Add(std::string_view key, std::string_view value);
	//
	bool Change(std::string_view key, std::string_view value);

	bool Del(std::string_view key);

	bool Get(std::string_view key, FileIniLine& ret);
private:
	std::vector<FileIniLine> _vecData;
	std::unordered_map<std::string, size_t> _mapKeyIndex;
};

class FileIni;
class FileIniSection
{
	friend class FileIni;
public:
	FileIniSection() {}
private:
	FileIniSection(FileIni* parent) :
		_ini{ parent }
	{}
public:
	/**
	* @brief 设置键值对
	* @param[in] key 键
	* @param[in] value 值
	*
	* @note 覆盖已有值，没有则添加
	*/
	void Set(std::string_view key, std::string_view value);
	/**
	* @brief 添加键值对
	* @param[in] key 键
	* @param[in] value 值
	*
	* @note 已有则不添加
	*/
	void Add(std::string_view key, std::string_view value);

	bool Change(std::string_view key, std::string_view value);
	/**
	* @brief 删除键值对
	* @param[in] key 键
	*/
	bool Del(std::string_view key);
	/**
	* @brief 获取键值对
	* @param[in] key 键
	*/
	std::string Get(std::string_view key);
private:
	std::vector<size_t> _allSectionNode;
	FileIni* _ini;
};
//! ini文件解析
class FileIni
{
	friend class FileIniSection;
public:
	FileIni();

	bool Open(std::string_view path_name);

	bool Save(std::string_view path_name);

	bool DelSection(std::string_view key);

	FileIniSection& AddSection(std::string_view name);

	FileIniSection& GetSection(std::string_view key);

	std::vector<std::string> GetAllSectionName();

private:
	std::vector<FileIniSectionNode> _allSection;
	std::unordered_map<std::string, FileIniSection> _mapSection;
	FileIniSection _secNull;
};


}