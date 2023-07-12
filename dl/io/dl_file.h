/**
* @file		dl_file.h
* @brief	文件系统
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-09
*
* @note		封装简化一些操作系统的文件操作。
*
* @note		原则0：使用/表示路径
* @note		原则1：路径的结尾规定带有/，因为cd到盘根路径必须加/，还因为相对路径不以/开头
* @note		原则2：优先使用相对路径，相对路径开头不带有/
* @note		原则3：/表示根路径、./表示当前目录、../表示上一目录
*
* @note		优先使用C++文件流，为了兼容再以C文件操作实现。
* @note		构造path后基于wstring字符串
* @note		由于std::filesystem的字符编码，为了便于使用，所以封装一层
*/
#pragma once

//#include <filesystem>
#include <string>
#include <vector>
#include <fstream>

#include "memory/dl_buffer.h"

namespace dl::File
{
	std::u8string_view cast_u8string(std::string_view str)
	{
		return std::u8string_view((char8_t*)str.data(), str.size());
	}

/**
* @brief 遍历文件夹所有文件
* @param[in] path 路径
* @param[out] ret 返回的文件名
* @param[in] regex 正则表达式，例如 .(png|jpg)$
* @param[in] recursion 递归文件夹
*/
void GetPathFileAll(std::string_view path, std::vector<std::string>& ret,
	std::string_view regex = "", bool recursion = true);


/**
* @brief 打开一个文件（只读），可能从压缩包内读取
* @param[in] path_name 路径名称
* @param[in] binary 是否以二进制模式打开
* @retval 文件句柄
*
* @note 如果成功读取，则用户需要手动释放文件
*/
FILE* GetFile(std::string_view path_name, bool is_binary = true);

std::ifstream Get(std::string_view path_name, bool is_binary = true);

/**
* @brief 将文本文件从mb转到utf-8
* @param[in] path_name 路径名称
* @param[in] out 输出文件的路径名称
* @retval 如果失败，会输出日志
*/
bool ConvertMb2U8(std::string_view path_name, std::string_view out);

/**
* @brief 返回文件内存
* @param[in] path_name 路径名称
* @retval 需要手动释放内存
*/
Buffer GetBuffer(std::string_view path_name);

/**
* @brief 返回文件内存
* @param[in] ifs 文件句柄
* @retval 需要手动释放内存
*/
Buffer GetBuffer(ifstream& ifs);

/**
* @brief 将内存保存为文件
* @param[in] buf 内存
* @param[in] path_name 保存路径（文件夹必须存在）
*/
bool SaveBuffer(const Buffer& buf, std::string_view path_name)
{
	std::ofstream ofs(CodeCvt::cvt_u8_mb(path_name), std::ios::binary);
if (!ofs.is_open())
	return false;
ofs.write((char*)buf._p, buf._size);
return true;
}

///**
//* @brief 返回文件Blake2b值
//* @param[in] path_name 路径名称
//* @param[out] Blake2b 返回值（512位）
//*/
//bool HashBlake2b(std::string_view path_name, Crypto::Blake2b& blake2b);
//
///**
//* @brief 效验文件Blake2b值
//* @param[in] path_name 路径名称
//* @param[in] digest 消息摘要（512位）
//*/
//bool HashBlake2bCheck(std::string_view path_name, const Crypto::Blake2b& digest);

/**
* @brief 返回文件crc32值
* @param[in] path_name 路径名称
* @retval 0代表失败
*/
uint32_t GetCrc32(std::string_view path_name);


/**
* @brief 返回文件是否存在
* @param[in] path_name 路径名称
* @note 不包含压缩包内文件
*/
bool IsExist(std::string_view path_name)
{
path p{ cast_u8string(path_name) };
return exists(p);
}

/**
* @brief 删除文件或路径
* @param[in] path_name 路径名称
* @param[in] all 为真时可以删除非空文件夹
* @retval 删除失败返回假
*/
bool Delete(std::string_view path_name, bool all = false)
{
path p{ cast_u8string(path_name) };
return all ? remove_all(p) : remove(p);
}

/**
* @brief 删除文件夹内容，但不删除文件夹
* @param[in] path_name 路径名称
* @note 文件夹不存在则什么都不做
*/
void DeleteContent(std::string_view path_name)
{
path p{ cast_u8string(path_name) };
if (!exists(p))
	return;
for (auto& de : std::filesystem::directory_iterator(p))
{
	std::filesystem::remove_all(de.path());
}
}

/**
* @brief 复制文件
* @param[in] source 源文件
* @param[in] target 目标文件
* @note 文件夹不存在会失败
*/
bool Copy(std::string_view source, string_view target)
{
path p0{ cast_u8string(source) };
path p1{ cast_u8string(target) };
std::error_code e;
copy(p0, p1, e);
if (e)
{
	debug_err(toString(e));
	return false;
}
return true;
}

/**
* @brief 返回文件后缀
* @param[in] path_name
* @param[in] has_dot	是否含有“.”，比如.txt而不是txt
*/
std::string GetExtension(std::string_view path_name, bool has_dot = false)
{
path p{ cast_u8string(path_name) };
string ret = CodeCvt::cvt_wc_u8(p.extension().c_str());
if (!has_dot && !ret.empty())
	return string{ ret.begin() + 1, ret.end() };
return ret;
}

/**
* @brief 返回文件名
* @param[in] path_name
*/
std::string GetFilename(std::string_view path_name)
{
path p{ cast_u8string(path_name) };
return CodeCvt::cvt_wc_u8(p.filename().c_str());
}

/**
* @brief 返回文件名不含后缀
* @param[in] path_name
*/
std::string GetStem(std::string_view path_name)
{
path p{ cast_u8string(path_name) };
return CodeCvt::cvt_wc_u8(p.stem().c_str());
}
/**
* @brief 创建目录
* @param[in] path 路径
*/
bool CreateDirectory(std::string_view path)
{
//create_directory要求父目录存在？？
std::filesystem::path p{ cast_u8string(path) };
return create_directories(p);
}

/**
* @brief 返回文件最后修改时间
* @param[in] path_name 路径名称
* @note 复制相同文件也会更新，建议使用GetCrc32
*/
time_t GetFileLastWriteTime(std::string_view path_name);



/**
* @brief 判断路径内的文件是否有修改（包括增加、删除文件）
* @param[in] path_name 路径名称
* @param[in] cache 用于生成和保存的文件信息的文件
* @param[in] update cache文件如果存在且不匹配，是否更新cache
*
* @note 第一次必然返回真，然后根据文件信息生成cache文件。下次调用会依据cache文件判断路径内文件是否有修改
* 发生错误返回真
* @note 根据文件修改时间判断
*/
bool CheckPathFileModified(std::string_view path_name, std::string_view cache, bool update);

/**
* @brief 返回工作目录
*/
std::string GetPathCurrent()
{
path p = current_path();
std::string ret = CodeCvt::cvt_wc_u8(p.c_str());
ret += '/';
String::CvtPathSlash(ret);
return ret;
}

/**
* @brief 返回临时目录
* @note 这个位置进行文件写入，容易引起误杀，请改用g_factory的接口
*/
std::string GetPathTemp()
{
path p = temp_directory_path();
std::string ret = CodeCvt::cvt_wc_u8(p.c_str());
String::CvtPathSlash(ret);
return ret;
}
/**
* @brief 返回文件最后修改时间
* @param[in] path_name 路径名称
*/
std::file_time_type GetFileLastWriteTime(std::string_view path_name)
{
return last_write_time(path_name);
}

//! C++20才有标准化的转换方式s
string LastWriteTimeTostring(const std::file_time_type& ftime)
{
string str;
std::time_t cftime = file_time_type::clock::time_point(ftime).time_since_epoch();
std::time_t cftime = std::chrono::system_clock::to_time_t();
return std::asctime(std::localtime(&cftime));
}
	
}