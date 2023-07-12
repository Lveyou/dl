#include "io/dl_file.h"

namespace dl
{


Buffer File::GetBuffer(ifstream& ifs)
{
	Buffer ret;

	ifs.seekg(0, std::ios::end);
	ret._size = ifs.tellg();
	ifs.seekg(0, std::ios::beg);


	ret._p = new byte[ret._size];
	ifs.read((char*)ret._p, ret._size);
	ifs.seekg(0, std::ios::beg);
	return ret;
}


dnd::Buffer File::GetBuffer(string_view path_name)
{
	ifstream ifs;
	if (!GetFile(path_name, ifs, true))
	{
		debug_err("文件打开失败: " + string{ path_name });
		return {};
	}
	return GetBuffer(ifs);
}


bool File::HashBlake2b(string_view path_name, Crypto::Blake2b& blake2b)
{
	Buffer buf = GetBuffer(path_name);
	if (buf.Empty())
		return false;

	blake2b = Crypto::HashBlake2b(buf);
	buf.Delete();

	return true;
}


bool File::HashBlake2bCheck(string_view path_name, const Crypto::Blake2b& digest)
{
	Buffer buf = GetBuffer(path_name);
	if (buf.Empty())
		return false;

	bool ret = Crypto::HashBlake2bCheck(buf, digest);
	buf.Delete();

	return ret;
}


uint32_t File::GetCrc32(string_view path_name)
{
	Buffer buf = GetBuffer(path_name);
	if (buf.Empty())
		return 0;

	uint32_t ret = Crypto::HashCrc32(buf);
	buf.Delete();
	return ret;
}


void File::GetPathFileAll(string_view path, vector<string>& ret, string_view regex, bool recursion)
{
	//构造path后是wstring，最后返回再转为utf-8

	using directory_iterator = std::filesystem::directory_iterator;
	list<directory_iterator> vec_path;

	directory_iterator path_iter{ cast_u8string(path) };
	vec_path.push_back(path_iter);

	bool no_reg = true;
	std::regex reg;
	if (!regex.empty())
	{
		reg = string{ regex };
		no_reg = false;
	}


	operate_front(vec_path, [&](const directory_iterator& iter_path)
		{
			for (auto& fe : iter_path)
			{
				if (fe.status().type() == std::filesystem::file_type::directory)
				{
					if(recursion)
						vec_path.emplace_back(directory_iterator{ fe });
				}
				else
				{
					string path_name = CodeCvt::cvt_wc_u8(fe.path().c_str());
					String::CvtPathSlash(path_name);

					if (no_reg || std::regex_search(path_name, reg))
						ret.emplace_back(path_name);
				}
			}
		});
}


FILE* File::GetFile(string_view path_name, bool is_binary /*= true*/)
{
	//fp = nullptr;
	//fopen_s(&fp, CodeCvt::cvt_u8_mb(path_name).c_str(), is_binary ? "rb" : "r");
	//if (fp == nullptr)
	//	return 0;
	//return 1;
	return nullptr;
}

ifstream File::Get(string_view path_name, bool is_binary /*= true*/)
{
	//CodeCvt::cvt_u8_mb(path_name)
	//ifs.open(, is_binary ? (ifstream::binary | ifstream::in) : ifstream::in);
	ifstream ret;
	ret.open(path_name, is_binary ? (ifstream::binary | ifstream::in) : ifstream::in);
	return ret;
}


bool File::ConvertMb2U8(string_view path_name, string_view out)
{
	std::ifstream ifs = Get(path_name, false);
	if (!ifs.is_open())
	{
		log_err("转换文件编码，文件加载失败：" + string{ path_name });
		return false;
	}


	std::ofstream ofs;
	ofs.open(out);
	if (!ofs.is_open())
	{
		log_err("转换文件编码，文件创建失败：" + string{ out });
		return false;
	}

	std::istreambuf_iterator<char> beg(ifs), end;
	string str(beg, end);
	ifs.close();

	std::string str_u8 = CodeCvt::cvt_mb_u8(str.c_str());
	ofs << str_u8;

	return true;
}

time_t File::GetFileLastWriteTime(string_view path_name)
{
	struct _stat64 fileInfo;
	string p = CodeCvt::cvt_u8_mb(path_name);
	if (_stat64(p.c_str(), &fileInfo) != 0)
	{
		debug_err("获取文件信息失败: " + string{ path_name });
	}
	return fileInfo.st_mtime;
}


bool File::CheckPathFileModified(string_view path_name, string_view cache, bool update)
{
	debug(format("尝试对文件夹进行改动检查：{}，cache：{}", path_name, cache));


	constexpr uint32_t VERSION = 0;
	struct SL
	{
		uint32_t _crc32;//32
		char _pathName[520];//992
	};

	if (!IsExist(cache))
	{//cache文件不存在

		//按遍历加入即可
		list<SL> list_sl;

		vector<string> mul_file;
		GetPathFileAll(path_name, mul_file);

		//遍历文件夹所有文件，记录{path_name, write_time}
		for (auto& iter : mul_file)
		{
			debug("开始读取文件：" + iter);

			//
			uint32_t crc32 = GetCrc32(iter);
			SL sl;
			sl._crc32 = crc32;
			strcpy_s(sl._pathName, iter.c_str());

			list_sl.emplace_back(sl);
		}

		//写入cache文件
		StreamOutput s;

		s.Write(&VERSION);
		s.Write(&list_sl);

		//
		s.Save(cache);

	}
	else
	{//cache文件存在
		StreamInput s;

		if (!s.LoadFromFile(cache))
		{
			debug_err("输入流从cache加载失败：" + string{ cache });
			return true;
		}

		//
		uint32_t version;
		s.Read(&version);
		if (version != VERSION)
		{
			debug_err("VERSION值不匹配！");
			return true;
		}

		list<SL> list_sl;
		s.Read(&list_sl);

		//读取到cache文件数据后，再与现有文件比对
		bool not_match = false;

		vector<string> mul_file;
		GetPathFileAll(path_name, mul_file);

		//数量不一致
		if (list_sl.size() != mul_file.size())
		{
			not_match = true;
		}
		else
		{
			auto iter = list_sl.begin();
			//遍历文件夹所有文件
			for (auto& iter_file : mul_file)
			{
				//已经数据不够，说明新增加了文件
				if (iter == list_sl.end())
				{
					not_match = true;
					break;
				}

				//比较操作
				uint32_t crc32 = GetCrc32(iter_file);

				if (crc32 != iter->_crc32
					|| iter_file != iter->_pathName)
				{
					debug_msg(format("此文件发生了修改（或新增）：{}，crc32：{} -> {}",
						iter_file, iter->_crc32, crc32));
					not_match = true;
					break;
				}

				++iter;
			}
		}



		if (not_match && update)
		{
			//删除
			Delete(cache);

			//再重建
			if (CheckPathFileModified(path_name, cache, false) == false)
				debug_err("此处应该返回真。");
		}
		return not_match;
	}
	return true;
}

}