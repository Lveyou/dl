#include "dl_language.h"

#include "io/dl_file_csv.h"
#include "system/dl_platform.h"

namespace dl
{

Language* g_lang;

Language::Language() :
	_typeCur(0)
{
}

void Language::LoadCsv(std::string_view path_name)
{
	Vector2<std::string> mul_str;
	if (!FileCsv::Read(path_name, mul_str))
		return;

	assert(0);
	//if (mul_str.GetWidth() != 2)
	//{
	//	log_err("列数不为2：{}", path_name);
	//	return;
	//}

	//bool first = true;
	//for (std::size_t j = 0; j < mul_str.GetHeight(); ++j)
	//{
	//	if (first)
	//	{//读首行标记
	//		std::span<std::string> vec_str = mul_str[j];

	//		//语言标签已存在
	//		if (!_vecName.empty())
	//		{
	//			if (_vecName.size() + 2 != vec_str.size())
	//			{
	//				log_err("语言标签已存在，请勿重复定义：{}", path_name);
	//				return;
	//			}
	//			for (size_t i = 0; i != _vecName.size(); ++i)
	//			{
	//				if (_vecName[i] != vec_str[i + 2])
	//				{
	//					log_err("语言标签不匹配：{}, {}, {}, {}", path_name, i + 2, _vecName[i], vec_str[i + 2]);
	//					return;
	//				}
	//			}
	//		}
	//		else
	//		{//不存在时则记录
	//			for (size_t i = 2; i != vec_str.size(); ++i)
	//			{
	//				_vecName.push_back(vec_str[i]);
	//			}
	//		}
	//		first = false;
	//	}
	//	else
	//	{
	//		if (buffer.empty())
	//			continue;

	//		std::vector<std::string> vec_str = buffer;

	//		if (vec_str.size() != _vecName.size() + 2)
	//		{
	//			log_err("拆分后，元素数量不匹配：", path_name);
	//			return;
	//		}

	//		auto& iter = _map2.Add({ buffer[1], buffer[0] });
	//		for (size_t i = 2; i != buffer.size(); ++i)
	//		{
	//			iter._str.push_back(buffer[i]);
	//		}
	//	}
	//}
}

std::string_view Language::Get(std::string_view tag, std::string_view name)
{
	Node* node = _map2.Get({ std::string{name}, std::string{tag} });

	if (node)
		return node->_str[_typeCur];

	log_err("返回语言配置失败: {}, {}", tag, name);
	return "not_find";
}

const std::vector<std::string>& Language::GetLangAll()
{
	return _vecName;
}

Language::~Language()
{
}

std::string_view lang(std::string_view tag_name)
{
	if (tag_name.empty())
		return "";
	if (tag_name[0] != '@')
		return tag_name;

	if (tag_name.size() > 1
		&& tag_name[1] == '@')
	{//前面两个@@转义为@
#if DL_PLATFORM == DL_PLATFORM_ANDROID
		return std::string_view(tag_name.begin() + 1, tag_name.size() - 1);
#else
		return std::string_view(tag_name.begin() + 1, tag_name.end());
#endif
	}
	std::string ret = std::string(tag_name.begin() + 1, tag_name.end());
	std::vector<std::string> vec = String::Split(ret, '.');
	if (vec.size() != 2)
	{
		log_err("分解语言配置失败：{}，你应该输入例如：@menu.start", tag_name);
		return "split_error";
	}

	return g_lang->Get(vec[0], vec[1]);
}

}
