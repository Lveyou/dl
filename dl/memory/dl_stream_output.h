/**
* @file		dl_stream_output.h
* @brief	输出流
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-23
*
* @note		用于向一块内存写入各类型的数据
*/
#pragma once

#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <string>

#include "base/dl_concept.h"
#include "math/dl_algorithm.h"
#include "memory/dl_buffer.h"
#include "memory/dl_memory.h"

namespace dl
{
//! 二进制输出流
class StreamOutput
{
public:
	StreamOutput();
	~StreamOutput();

	/**
	* @brief 返回指向的内存指针
	*/
	const std::byte* GetData();


	BufferView GetBuffer()
	{
		return _buf;
	}
	Buffer ToBuffer()
	{
		return _buf;
	}

	/**
	* @brief 写入一个对象
	*/
	template <IsCopyable T>
	void Write(const T* data)
	{
		Write(data, sizeof(T));
	}

	//---------------------------------------------特殊内容写入---------------------------
	/**
	* @brief 写入一个类型以64位，对于在64位平台的大小不一致，所以特殊处理
	*/
	template <typename T>
	void Write64(const T* data)
	{
		uint64_t temp = uint64_t(*data);
		Write(&temp, sizeof(uint64_t));//防止64位递归调用
	}
	/**
	* @brief 写入C风格字符串
	*/
	void WriteCString(const char* str)
	{
		Write(str, strlen(str) + 1);
	}

	template <typename T>
	void Write(const std::list<T>* container)
	{
		Write64(pointer(container->size()));
		for (auto& iter : *container)
		{
			Write(&iter);
		}
	}

	template <typename T>
	void Write(const std::vector<T>* container)
	{
		Write64(pointer(container->size()));
		for (auto& iter : *container)
		{
			Write(&iter);
		}
	}

	void Write(const std::string* str)
	{
		Write64(pointer(str->size()));
		for (auto& iter : *str)
		{
			Write(&iter);
		}
	}

	template <typename K, typename V>
	void Write(const std::map<K, V>* container)
	{
		Write64(pointer(container->size()));
		for (auto& iter : *container)
		{
			Write(&iter.first);
			Write(&iter.second);
		}
	}

	template <typename K, typename V>
	void Write(const std::unordered_map<K, V>* container)
	{
		Write64(pointer(container->size()));
		for (auto& iter : *container)
		{
			Write(&iter.first);
			Write(&iter.second);
		}
	}
	//----------------------------------------------------------------------------
	/**
	* @brief 写入一段数据，最基础操作
	*/
	void Write(const void* data, size_t byte_count);


	/**
	* @brief 填充一段数据，本质调用memset
	*/
	void Fill(int val, size_t byte_count);

	/**
	* @brief 保存到文件
	*/
	bool Save(std::string_view path_name, bool compress = false);

	/**
	* @brief 清除数据（移动head标记到内存最开始）
	*/
	void Clear();

	/**
	* @brief 返回 流位置
	*/
	size_t GetPos() { return _head; }

	/**
	* @brief 设置 流位置，如果内存不够会扩大
	*/
	void SetPos(size_t pos);

	/**
	* @brief 压缩当前内存
	*/
	void Compress(Memory::CompressMode mode);

	/**
	* @brief 标记内存已经被移走所有权，析构函数不再释放
	*/
	void SetDelete(bool d)
	{
		_delete = d;
	}
private:
	void _realloc(size_t size);

	Buffer _buf;
	size_t _head;
	bool _delete;//默认会删除堆内存
};
}