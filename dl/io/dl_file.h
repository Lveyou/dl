/**
* @file		dl_file.h
* @brief	文件系统
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-09
*
* @note		统一操作系统的文件操作
*
* @note		原则0：使用/表示路径分隔符
* @note		原则1：路径的结尾规定带有/，因为cd到盘根路径必须加/，还因为相对路径不以/开头
* @note		原则2：优先使用相对路径，相对路径开头不带有/
* @note		原则3：/表示根路径、./表示当前目录、../表示上一目录
* 
* @note		a表示当前目录下的文件
* @note		a/表示a文件夹
* @ntoe		a/b表示a文件夹中的b文件
* @ntoe		a/b/表示a文件夹中的b文件夹
* 
*
* @note		优先使用C++文件流，为了兼容再以C文件操作实现。
* @note		由于std::filesystem的字符编码，为了便于使用，所以封装一层
* 
* @note		命名规则：path表示路径、path_name表示路径的文件
*			file表示文件，folder表示文件夹、content表示所有内容
*/
#pragma once

#include <string>
#include <vector>
#include <fstream>

#include "base/dl_tree.h"
#include "memory/dl_buffer.h"
//! 文件系统
namespace dl::File
{


/**
* @brief 获取文件夹所有文件
* @param[in] path 路径
* @param[out] ret 返回的文件名
* @param[in] regex 正则表达式，例如 .(png|jpg)$
* @param[in] recursion 递归文件夹
* @retval 返回相对路径
*/
void GetPathFileAll(std::string_view path, std::vector<std::string>& ret,
	std::string_view regex = "", bool recursion = true);

struct SearchRule
{
	std::vector<std::string> _vecFmt;	// 要求的格式
	std::vector<std::string> _vecFilter;// 过滤的文件
};
/**
* @brief 获取文件夹所有文件
* @param[in] path 路径
* @param[out] ret 返回的文件名
* @param[in] rule 匹配规则
* @param[in] recursion 递归文件夹
* @retval 返回相对路径
*/
void GetPathFileAll(std::string_view path, std::vector<std::string>& ret,
	const SearchRule& rule, bool recursion = true);

/**
* @brief 获取文件夹当前内容
* @param[in] path 路径
* @param[out] ret 返回的目录
* @param[in] regex 正则表达式，例如 .(png|jpg)$
* @param[in] folder 是否包含目录
* @param[in] file 是否包含文件
* @note 排除特定文件写法：^(?!a.png$|b.jpg$).*.(png|jpg)$
* @retval 返回相对路径
*/
void GetPathContent(std::string_view path, std::vector<std::string>& ret,
	std::string_view regex = "", bool folder = true, bool file = true);

/**
* @brief 获取文件夹所有内容
* @param[in] path 路径
* @param[out] ret 返回的目录树
*/
void GetPathContentAll(std::string_view path, NTree<std::string>& ret);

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
* @brief 打开一个文件（只写）
* @param[in] path_name 路径名称
* @param[in] binary 是否以二进制模式打开
* @param[in] is_app 是否追加模式
* @retval 文件句柄
*
* @note 如果成功读取，则用户需要手动释放文件
*/
std::ofstream Set(std::string_view path_name, 
	bool is_binary = true, 
	bool is_app = false);

/**
* @brief 将文本文件从mb转到utf-8
* @param[in] path_name 路径名称
* @param[in] out 输出文件的路径名称
* @retval 如果失败，会输出日志
*/
bool ConvertMb2U8(std::string_view path_name, std::string_view out);

/**
* @brief 按文本读文件
* @param[in] path_name 路径名称
*/
std::string GetString(std::string_view path_name);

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
Buffer GetBuffer(std::ifstream& ifs);

/**
* @brief 将内存保存为文件
* @param[in] buf 内存
* @param[in] path_name 保存路径（文件夹必须存在）
*/
bool SaveBuffer(BufferView buf, std::string_view path_name);

/**
* @brief 将字符串保存为文件
* @param[in] buf 字符串buf
* @param[in] path_name 保存路径（文件夹必须存在）
*/
bool SaveString(BufferView buf, std::string_view path_name);

/**
* @brief 将字符串保存为文件
* @param[in] str 字符串
* @param[in] path_name 保存路径（文件夹必须存在）
*/
bool SaveString(std::string_view str, std::string_view path_name);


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
bool IsExist(std::string_view path_name);

/**
* @brief 删除文件或路径
* @param[in] path_name 路径名称
* @param[in] all 为真时可以删除非空文件夹
* @retval 删除失败返回假
*/
bool Delete(std::string_view path_name, bool all = false);

/**
* @brief 删除文件夹内容，但不删除文件夹
* @param[in] path_name 路径名称
* @note 文件夹不存在则什么都不做
*/
void DeleteContent(std::string_view path_name);

/**
* @brief 重命名文件
* @param[in] src 路径名称
* @param[in] tar 修改为
*/
bool Rename(std::string_view src, std::string_view tar);

/**
* @brief 从路径搜索文件
* @param[in] path 字符串
* @param[in] file_name 文件名
* @retval 返回完整路径，失败返回空
*/
std::string Search(std::string_view path, std::string_view file_name);

enum class CopyMode
{
	NONE,		//!< 文件已存在，则返回失败
	OVERRIDE,	//!< 覆盖
	SKIP,		//!< 跳过
};
/**
* @brief 复制文件或文件夹
* @param[in] source 源文件
* @param[in] target 目标文件
* @param[in] mode 复制模式
* @param[in] recursion 递归
*/
bool Copy(std::string_view source, std::string_view target,
	CopyMode mode = CopyMode::NONE, bool recursion = false);

/**
* @brief 返回文件后缀
* @param[in] path_name
* @param[in] has_dot	是否含有“.”，比如.txt而不是txt
*/
std::string GetExtension(std::string_view path_name, bool has_dot = false);

/**
* @brief 返回文件名
* @param[in] path_name
* @note a/b返回b，a/b/返回空
*/
std::string GetFileName(std::string_view path_name);
/**
* @brief 返回文件名不含后缀
* @param[in] path_name
* @note a/b返回b，a/b/返回空
*/
std::string GetStem(std::string_view path_name);
/**
* @brief 返回路径所在文件夹名
* @param[in] path_name
* @note a/b返回a，a/b/返回空
*/
std::string GetFolderName(std::string_view path_name);
/**
* @brief 返回文件所在路径
* @param[in] path_name 必须传入右斜杠
* @note a/b返回a/，a/b/返回a/b/，a/b/c.txt返回a/b/
*/
std::string GetFilePath(std::string_view path_name);
/**
* @brief 返回绝对路径
* @param[in] path_name
* 
* @note 空路径返回空
*/
std::string GetAbsolute(std::string_view path_name);
/**
* @brief 返回相对路径
* @param[in] path_name
* @param[in] path_base
* @retval 返回值带有./
* @note 效率较低，可以使用String::ErasePath移除头部字符串
*/
std::string GetRelative(std::string_view path_name, std::string_view path_base);
/**
* @brief 返回上一级路径
* @param[in] path_name 路径
* @retval 失败返回原路径
*/
std::string GetParentPath(std::string_view path_name);

/**
* @brief 创建目录
* @param[in] path 路径
* @retval 目录存在也返回真
*/
bool CreateFolder(std::string_view path);

/**
* @brief 返回文件最后修改时间
* @param[in] path_name 路径名称
* @note 复制相同文件也会更新，建议使用GetCrc32
*/
time_t GetLastWriteTime(std::string_view path_name);



/**
* @brief 判断路径内的文件是否有修改（包括增加、删除文件）
* @param[in] path_name 路径名称
* @param[in] rule 匹配规则
* @param[in] cache 用于生成和保存的文件信息的文件
* @param[in] update cache文件如果存在且不匹配，是否更新cache
*
* @note 第一次必然返回真，然后根据文件信息生成cache文件。下次调用会依据cache文件判断路径内文件是否有修改
* 发生错误返回真
* @note 根据文件修改时间判断
*/
bool CheckPathFileModified(std::string_view path_name, const SearchRule& rule, std::string_view cache, bool update);

//----------------------------常见路径----------------------------
/**
* @brief 返回资源路径
* @note	windows rw	exe	
* 		linux	rw
* 		android	rw	PathStorage + "assets/"
*/
std::string PathCurrent();
/**
* @brief 返回临时路径 rw
* @note 这个位置进行文件写入，容易引起误杀，请改用g_factory的接口
 *      安卓无法使用
*/
std::string PathTemp();
/**
* @brief 返回存储路径 rw
* @note windows AppData/Local/dl_test/
* 		linux
* 		android /storage/emulated/0/Android/data/com.dl.dl_test/files
*/
std::string PathStorage();
/**
* @brief 返回存储路径根位置 rw
* @note windows AppData/Local/
* 		linux
* 		android 与PathPublic等价
*/
std::string PathStorageRoot();
/**
* @brief 返回私有路径 rw
* @note windows AppData/LocalLow/dl_test
* 		linux
* 		android /data/user/0/com.dl.dl_test/files
* 安卓容量有限
*/
std::string PathPrivate();
/**
* @brief 返回公共路径 rw
* @note windows ProgramData/
* 		linux
* 		android /storage/emulated/0/
*/
std::string PathPublic();

/**
* @brief 返回常用路径
* @note 盘符、我的文件、主目录等
*/
std::vector<std::string> PathRegular();

////! C++20才有标准化的转换方式s
//string LastWriteTimeTostring(const std::file_time_type& ftime)
//{
//	string str;
//	std::time_t cftime = file_time_type::clock::time_point(ftime).time_since_epoch();
//	std::time_t cftime = std::chrono::system_clock::to_time_t();
//	return std::asctime(std::localtime(&cftime));
//}

void InitFileSystem();

//! 文件系统lua接口
namespace Lua
{
	inline std::vector<std::string> lua_GetPathFileAll_3(std::string_view path, std::string_view regex /*= ""*/, bool recursion /*= true*/)
	{
		std::vector<std::string> ret;
		GetPathFileAll(path, ret, regex, recursion);
		return ret;
	}
	inline std::vector<std::string> lua_GetPathFileAll_2(std::string_view path,
		std::string_view regex)
	{
		std::vector<std::string> ret;
		GetPathFileAll(path, ret, regex, true);
		return ret;
	}
	inline std::vector<std::string> lua_GetPathFileAll_1(std::string_view path)
	{
		std::vector<std::string> ret;
		GetPathFileAll(path, ret, "", true);
		return ret;
	}
}

}