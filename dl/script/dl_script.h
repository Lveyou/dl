/**
* @file		dl_script.h
* @brief	dl脚本语言
*
*
* @version	1.0
* @author	lveyou
* @date		24-05-30
*
* @note		尽量不依赖dl的其他文件
*/
#pragma once

#include <vector>
#include <list>
#include <unordered_map>
#include <functional>
#include <string>
#include <cassert>
#include <stack>

namespace dl
{
	using ScriptIndex = uint32_t;
	using ScriptInt = int64_t;
	using ScriptFloat = double;
	using ScriptString = std::string;

	//! 变量类型
	enum class ScriptVarType : ScriptIndex
	{
		E_null,			// 空
		E_int,			// 整数
		E_float,		// 浮点
		E_string,		// 字符串
		E_class,		// 类
		E_vector,		// 数组
		E_table,		// 表
		E_function,		// 函数
		E_userdata,		// 指针
		E_expr,			// 表达式
		E_operator,		// 操作符
		E_max
	};

	//! 变量
	struct ScriptVar
	{
		ScriptVarType _type;
		ScriptIndex _index;
	};
	
	using ScriptVector = std::vector<ScriptVar>;
	using ScriptTable = std::unordered_map<std::string, ScriptVar>;
	using ScriptFunction = std::function<int(ScriptVector)>;

	//! 操作类型
	enum class ScriptOperator : ScriptIndex
	{
		E_add,
		E_sub,
		E_mul,
		E_div,
	};
	//! 后缀表达式
	struct ScriptExpr
	{
		std::vector<ScriptVar> _allVar;
	};


	//! 变量空间
	struct ScriptVarSpace
	{
		std::vector<ScriptInt> _vecInt;
		std::vector<ScriptFloat> _vecFloat;
		std::vector<ScriptString> _vecString;
		std::vector<ScriptTable> _vecClass;
		std::vector<ScriptVector> _vecVector;
		std::vector<ScriptTable> _vecTable;
		std::vector<ScriptFunction> _vecFunction;
		std::vector<void*> _vecUserdata;
		std::vector<ScriptExpr> _vecExpr;
		std::vector<ScriptOperator> _vecOperator;
	};
	
	//! 控制语句
	struct ScriptControlIf
	{
		ScriptExpr _cond;
		ScriptSegment _seg;
	};
	struct ScriptControlIfElse
	{
		ScriptExpr _cond;
		ScriptSegment _seg;
	};
	struct ScriptControlElse
	{
		ScriptExpr _cond;
		ScriptSegment _seg;
	};
	struct ScriptControlFor
	{
		std::array<ScriptExpr, 3> _cond;
		ScriptSegment _seg;
	};
	struct ScriptControlWhile
	{
		ScriptExpr _cond;
		ScriptSegment _seg;
	};

	enum class ScriptSegmentType : ScriptIndex
	{
		E_expr,
		E_if,
		E_ifelse,
		E_else,
		E_while,
		E_for,
	};

	//! 代码段
	struct ScriptSegment
	{
		ScriptSegmentType _type;
		ScriptExpr _expr;
		size_t _lineNumber; // 行号
	};
	//! 代码块
	struct ScriptBlock
	{
		std::vector<ScriptVarSpace> _allVarSpace;
		std::vector<ScriptSegment> _allSeg;
		size_t _cur; // 当前位置
		std::string _name;
	};

	//! 虚拟机
	class ScriptVM
	{
	public:
		void Execute(const ScriptBlock& block);
	private:
		ScriptVarSpace* _varGlobal;
		std::vector<ScriptVarSpace*> _varLocal;

		void _exec_expr(const ScriptExpr& expr);

		ScriptOperator& _get_var_operator(const ScriptVar& var)
		{
			assert(var._type == ScriptVarType::E_operator);
			return _varGlobal->_vecOperator[var._index];
		}

		ScriptVar _op_add(const std::vector<ScriptVar>& vec_var, std::stack<size_t>& stack_var);
	};

	//! 管理器
	class ScriptSystem
	{
	public:
		ScriptBlock Compile(std::string_view src);
	private:
		// 关键字
		std::unordered_map<std::string, int> _allKeyword;
		// 变量空间池
		std::list<ScriptVarSpace*> _listVarSpaceFree;
	};

	extern ScriptSystem* g_script;
}