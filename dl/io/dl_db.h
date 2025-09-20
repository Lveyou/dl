/**
* @file		dl_db.h
* @brief	数据库操作
*
*
* @version	1.0
* @author	lveyou
* @date		24-04-18
*
* @note		支持sqlite
*/
#pragma once

#include <string>

#include "base/dl_vector2.h"

struct sqlite3;

//! 数据库
namespace dl::DB
{

//! SQLite 数据库
class Sqlite
{
public:
	static Sqlite* Create()
	{
		Sqlite* ret = new Sqlite;
		return ret;
	}
	/**
	* @brief 打开数据库
	* @param[in] path_name 文件路径
	*/
	bool Open(std::string_view path_name);
	/**
	* @brief 执行sql语句
	* @param[in] str sql语句
	*/
	dl::Vector2<std::string> Exec(std::string_view str);

	~Sqlite();
private:
	sqlite3* _data;
};
}