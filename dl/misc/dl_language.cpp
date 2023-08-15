#include "dl_language.h"

#include "io/dl_file_csv.h"

namespace dl
{

Language* g_lang;

Language::Language() :
	_typeCur(0)
{
}

void Language::LoadCsv(std::string_view path_name)
{
	std::vector<std::vector<std::string>> mul_str;
	if (!FileCsv::Read(path_name, mul_str))
		return;

	bool first = true;
	for (auto& buffer : mul_str)
	{
		if (first)
		{//读首行标记
			if (buffer.empty())
			{
				log_err("首行为空：{}", path_name);
				return;
			}

			std::vector<std::string>& vec_str = buffer;

			if (vec_str.empty()
				|| vec_str.size() < 3)
			{
				log_err("拆分后，元素数量过少（首行）：{}", path_name);
				return;
			}

			//语言标签已存在
			if (!_vecName.empty())
			{
				if (_vecName.size() + 2 != vec_str.size())
				{
					log_err("语言标签已存在，且当前文件过少：{}", path_name);
					return;
				}
				for (size_t i = 0; i != _vecName.size(); ++i)
				{
					if (_vecName[i] != vec_str[i + 2])
					{
						log_err("语言标签不匹配：{}, {}, {}, {}", path_name, i + 2, _vecName[i], vec_str[i + 2]);
						return;
					}
				}
			}
			else
			{//不存在时则记录
				for (size_t i = 2; i != vec_str.size(); ++i)
				{
					_vecName.push_back(vec_str[i]);
				}
			}
			first = false;
		}
		else
		{
			if (buffer.empty())
				continue;

			std::vector<std::string> vec_str = buffer;

			if (vec_str.size() != _vecName.size() + 2)
			{
				log_err("拆分后，元素数量不匹配：", path_name);
				return;
			}

			auto& iter = _map2.Add({ vec_str[1], vec_str[0] });
			for (size_t i = 2; i != vec_str.size(); ++i)
			{
				iter._str.push_back(vec_str[i]);
			}
		}
	}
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

}
