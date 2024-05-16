/**
* @file		dl_tool_archiver.h
* @brief	归档器，将文件夹变为一个文件
*
*
* @version	1.0
* @author	lveyou
* @date		24-05-16
*
* @note		
*/
#pragma once

#include <memory/dl_buffer.h>


namespace dl::Tool
{
	constexpr uint16_t ARCHIVER_TYPE = 0x4002;
	constexpr uint8_t ARCHIVER_VERSION = 1;

//! 
class Archiver
{
public:
	enum class CompressMode
	{
		NONE,
		ZIP,
		LZ4
	};
	struct Param
	{
		std::string _src;
		std::string _out;
		CompressMode _mode;
		bool _bCrc;
	};
	static void Compress(const Param& p)
	{
		std::vector<std::string> vec_file;
		File::GetPathFileAll(p._src, vec_file);
		if (vec_file.empty())
		{
			log_warn("文件数量为0！");
		}
		StreamOutput s;

		Head head;
		head._type = ARCHIVER_TYPE;
		head._version = ARCHIVER_VERSION;
		head._mode = p._mode;
		head._count = vec_file.size();
		s.Write(&head);
		
		for (auto& iter : vec_file)
		{
			uint32_t crc = 0;
			Buffer buf = File::GetBuffer(iter);
			if (p._bCrc)
				crc = Crypto::HashCrc32(buf);
			s.Write(crc);
			s.Write(iter);
			s.Write(buf);
		}
	}
	static void Dempress(std::string_view src, std::string_view out)
	{
		File::GetPathFileAll()
	}
private:
	struct Head
	{
		uint16_t _type;
		uint8_t _version;
		uint8_t _modeCompress;
		uint16_t _count;
		uint32_t _size;
	};
};

}
