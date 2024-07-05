/**
* @file		dl_script_test.h
* @brief	dl脚本测试用例
*
*
* @version	1.0
* @author	lveyou
* @date		24-07-05
*
*/
#pragma once

#include "script/dl_script.h"

namespace dl
{
	// 基础
	constexpr std::string_view SCRIPT_TEST_BASE = R"(
print "hello dl!"
)";
	// 表达式
	constexpr std::string_view SCRIPT_TEST_EXPR = R"(
a = 0
b = 1
c = 2
d = 3
print a + b - c * d / 5
print "结果应该为0"
)";
	// 字符串
	constexpr std::string_view SCRIPT_TEST_STRING = R"(
a = "hello"
b = "dl"
print a+" "+b+"!"
)";
	// 断言
	constexpr std::string_view SCRIPT_TEST_ASSERT = R"(
a = 1
assert a == 1
assert a == 0
)";

	inline void TestScript(std::string_view str)
	{
		ScriptBlock block = g_script->Compile(str);

		ScriptVM vm;
		vm.Execute(block);
	}

	inline void TestScriptAll()
	{
		TestScript(SCRIPT_TEST_BASE);
		TestScript(SCRIPT_TEST_EXPR);
		TestScript(SCRIPT_TEST_STRING);
		TestScript(SCRIPT_TEST_ASSERT);
	}
}