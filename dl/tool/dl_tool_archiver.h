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
	struct Param
	{
		std::string _src;
		std::string _out;
		Memory::CompressMode _compressMode;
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
		std::unordered_map<std::string, uint64_t> all_file;

		StreamOutput s;
		for (auto& iter : vec_file)
		{
			Buffer buf = File::GetBuffer(iter);
			uint32_t crc = 0;
			if (p._bCrc)
				crc = Crypto::HashCrc32(buf);

			all_file[File::GetRelative(iter, p._src)] = s.GetPos();
			s.Write(&crc);
			s.Write(&buf);
		}
		Head head;
		head._type = ARCHIVER_TYPE;
		head._version = ARCHIVER_VERSION;
		head._modeCompress = p._compressMode;
		head._sizeCompress = s.GetPos();

		s.Compress(p._compressMode);

		StreamOutput s_all;

		s_all.Write(&head);
		s_all.Write(&all_file);
		s_all.Write(s.GetBuffer(), s.GetPos());

		s_all.Save(p._out);
	}
	static bool Dempress(std::string_view src, std::string_view out)
	{
		StreamInput s_all;
		if (!s_all.LoadFromFile(src))
		{
			log_err("加载文件失败：{}", src);
			return false;
		}

		Head head;
		s_all.Read(&head);

		if (head._type != ARCHIVER_TYPE)
		{
			log_err("文件类型错误：{}", src);
			return false;
		}
		if (head._version != ARCHIVER_VERSION)
		{
			log_err("存档版本错误：{}", src);
			return false;
		}
		std::unordered_map<std::string, uint64_t> all_file;
		s_all.Read(&all_file);

		Buffer buf_temp; 
		BufferView buf;
		if (head._modeCompress == Memory::E_LZ4)
		{
			buf_temp = Memory::DecompressLz4(
				{ s_all.GetCurrent(), s_all.GetRemain() }, (size_t)head._sizeCompress);
			buf = buf_temp;
		}
		else if (head._modeCompress == Memory::E_ZIP)
		{
			buf_temp = Memory::DecompressZip(
				{ s_all.GetCurrent(), s_all.GetRemain() }, (size_t)head._sizeCompress);
			buf = buf_temp;
		}
		else
			buf = { s_all.GetCurrent(), s_all.GetRemain() };

		size_t count = 0;
		for (auto& [name, offset] : all_file)
		{
			std::byte* p = buf.data() + offset;
			uint32_t crc = *(uint32_t*)p;
			p += sizeof(uint32_t);
			std::size_t size_file = (std::size_t)*(uint64_t*)p;
			p += sizeof(uint64_t);
			std::string path_name = out + name;

			if (!File::CreateFolder(File::GetFilePath(path_name)))
			{
				log_err("路径创建失败：{}", File::GetFilePath(path_name));
				continue;
			}
			if (!File::SaveBuffer(
				{ p, size_file }, path_name))
			{
				log_err("文件保存失败：{}", path_name);
				continue;
			}
			++count;
		}
		return count == all_file.size();
	}
private:
	struct Head
	{
		uint16_t _type;
		uint8_t _version;
		uint8_t _modeCompress;
		uint64_t _sizeCompress;	// 包原大小（压缩前），不包含头
	};
	// 文件列表
	// name、offset
	
	// 文件格式
	// crc、buffer
};

}
