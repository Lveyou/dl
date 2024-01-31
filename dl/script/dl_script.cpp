#include "dl_script.h"



namespace dl::Script
{
void log_script(std::string_view str)
{
	log_msg0(str);
}

int Script_print(const std::vector<Variable>& param)
{
	if (param.size() < 1)
		return -1;
	log_script(param[0].GetString());
	return 0;
}

Manager::Manager()
{
	RegisterFuntion("print", Script_print);
}

struct Word
{
	enum Flag
	{
		NORMAL,
		STRING,
	};
	Word():
		_flag{Flag::NORMAL}
	{}
	Word(Flag flag, std::string_view str) :
		_flag{ flag },
		_str{ std::string{str} }
	{}
	Flag _flag;
	std::string _str;
};

void Manager::Call(std::string_view str)
{
	constexpr bool SHOW_LOG = true;
	if (SHOW_LOG)
	{
		log_test("{:=^32}", "开始执行脚本");
		log_test("源：\n{}", str);
	}
	std::vector<Segment> vec_seg;
	

	std::size_t beg = 0;
	std::size_t end = 0;
	std::vector<Word> vec_word;

	enum class State
	{
		FREE,// 空闲
		NORMAL,// 单词匹配
		STRING,// 字符串
	};
	State state = State::FREE;

	// 构造当前
	auto fn_string = [&]() {
#if DL_PLATFORM == DL_PLATFORM_WIN32
		return std::string_view{ str.begin() + beg, str.begin() + end };
#else
		return std::string_view{ str.begin(), end - beg };
#endif
		};
	// 构造word
	auto fn_make_word = [&](Word::Flag flag) {
		std::string_view word = fn_string();
		if (!word.empty())
		{
			if (SHOW_LOG)
			{
				log_test("匹配到flag{}：[{}]", (int)flag, word);
			}
			vec_word.push_back({ flag, word });
		}
		};
	// 单行完成
	auto fn_line = [&]() {
		if (SHOW_LOG)
		{
			log_test("单行完成，词数量 {}", vec_word.size());
		}
		if (vec_word.empty())
		{
			log_warn("空行！");
			return;
		}
		std::vector<Variable> vec_var;
		for (Word& word : vec_word)
		{
			if (SHOW_LOG)
			{
				log_test("{}: {}", (int)word._flag, word._str);
			}
			if (word._flag == Word::STRING)
				vec_var.push_back({ word._str });
			else
			{
				vec_var.push_back({ 0, word._str });
			}
		}
		vec_seg.push_back({});
		Segment& seg = vec_seg.back();

		// 首字
		std::string_view word0 = vec_word[0]._str;
		if (word0.empty())
		{
			log_warn("首字为空！");
			return;
		}
		//
		if (word0[0] == '_')
		{// 局部变量
			seg._type = Segment::Type::SET_VARIABLE;
			seg._varName = vec_word[0]._str;
			seg._vecParam = { vec_var.begin() + 1, vec_var.end() };
		}
		else
		{
			auto iter = _allGlobalVar.find(std::string{word0});
			if (iter == _allGlobalVar.end())
			{

			}
			else
			{
				Variable& var = iter->second;
				seg._type = Segment::Type::CALL_FUNCTION;
				seg._varName = vec_word[0]._str;
				seg._vecParam = { vec_var.begin() + 1, vec_var.end() };
			}
		}
		vec_word.clear();
		};

	while (true)
	{
		char ch = str[end];
		switch (state)
		{
		case State::FREE:
		{
			if (ch == ' ' || ch == '\t' || ch == '\n')
			{
				++beg;
				++end;
			}
			else
			{
				state = State::NORMAL;
				++end;
			}
		}
		break;
		case State::NORMAL:
		{
			if (ch == ' ' || ch == '\t' || ch == '\n')
			{
				fn_make_word(Word::Flag::NORMAL);
				if(ch == '\n')
					fn_line(); // 解析单行
				++end;
				beg = end;
			}
			else if (ch == '\'' || ch == '\"')
			{
				state = State::STRING;
				++beg;
				++end;
			}
			else
				++end;
		}
		break;
		case State::STRING:
		{
			if (ch == '\'' || ch == '\"')
			{
				fn_make_word(Word::Flag::STRING);

				++end;
				beg = end; 
				state = State::NORMAL;
			}
			else
				++end;
		}
		break;
		default:
			break;
		}

		if (end >= str.size())
		{
			fn_make_word(Word::Flag::NORMAL);
			fn_line();
			break;
		}
	}

	if (SHOW_LOG)
	{
		log_test("{:=^32}", "词法分析完成");
	}
	for (auto& iter : vec_seg)
	{
		Execute(iter);
	}
}

void Manager::Test()
{
	Call(R"(
	print "hello lve!"
	_x = 1
	print _x
)"
	);
}

}