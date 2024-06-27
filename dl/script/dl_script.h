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
#include <variant>

namespace dl
{
	using ScriptIndex = uint32_t;
	using ScriptInt = int64_t;
	using ScriptFloat = double;
	using ScriptString = std::string; 
	
	struct ScriptVar;

	using ScriptVector = std::vector<ScriptVar>;
	using ScriptTable = std::unordered_map<std::string, ScriptVar>;
	using ScriptParam = const ScriptVector&;
	using ScriptFunction = std::function<int(ScriptParam)>;

	constexpr ScriptIndex SCRIPT_INDEX_NAG_1 = (ScriptIndex)-1;

	//! 变量类型（用户层面）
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
		E_operator,		// 操作符
		E_max
	};

	//! 操作类型
	enum class ScriptOperator : ScriptIndex
	{
		E_assign,	// 赋值
		E_add,	//
		E_sub,
		E_mul,
		E_div, 
	};

	//! 变量（大小严格控制）
	struct ScriptVar
	{
	public:
		ScriptVar()
		{
			_type = ScriptVarType::E_null;
		}
		ScriptVar(ScriptInt v)
		{
			_type = ScriptVarType::E_int;
			*(ScriptInt*)&_value = *(ScriptInt*)&v;
		}
		ScriptVar(ScriptFloat v)
		{
			_type = ScriptVarType::E_float;
			*(ScriptFloat*)&_value = *(ScriptFloat*)&v;
		}
		ScriptVar(ScriptOperator v)
		{
			_type = ScriptVarType::E_operator;
			*(ScriptOperator*)&_value = *(ScriptOperator*)&v;
		}
		ScriptVar(ScriptFunction v)
		{
			_type = ScriptVarType::E_function;
			*(ScriptFunction*)&_value = *(ScriptFunction*)&v;
		}


		ScriptInt ToInt() const
		{
			assert(_type == ScriptVarType::E_int);
			return *(ScriptInt*)&_value;
		}
		ScriptFloat ToFloat() const
		{
			assert(_type == ScriptVarType::E_float);
			return *(ScriptFloat*)&_value;
		}
		ScriptOperator ToOperator() const
		{
			assert(_type == ScriptVarType::E_operator);
			return *(ScriptOperator*)&_value;
		}
		ScriptFunction ToFunction() const
		{
			assert(_type == ScriptVarType::E_function);
			return *(ScriptFunction*)&_value;
		}
		ScriptVector ToVector() const
		{
			assert(_type == ScriptVarType::E_vector);
			return *(ScriptVector*)&_value;
		}
		ScriptVarType GetType() const { return _type; }
		std::string_view GetTypeString() const;
	public:
		ScriptVarType _type;
		uint8_t _indexVarSpace;	// 所在变量空间
		uint64_t _value;		// 基础类型直接存储
	};

	std::string to_string(const ScriptVar& var);

	enum class ScriptExprTokenType
	{
		ESET_variable,	// 变量
		ESET_literal,	// 字面量
		ESET_operator,	// 
	};

	//! 表达式token
	struct ScriptExprToken
	{
		ScriptExprTokenType _type;	// 类别
		std::string _str;			// 字符串内容（变量使用）
		ScriptVar _value;			// 值（表达式用、字面量）

		std::string GetTypeString() const
		{
			return "expr_token";
		}
	};

	//! 后缀表达式
	struct ScriptExpr
	{
		std::vector<ScriptExprToken> _allToken;
	};


	//! 变量空间
	struct ScriptVarSpace
	{
		std::vector<ScriptString> _vecString;
		std::vector<ScriptTable> _vecClass;
		std::vector<ScriptVector> _vecVector;
		std::vector<ScriptTable> _vecTable;
		std::vector<ScriptFunction> _vecFunction;
		std::vector<ScriptExpr> _vecExpr;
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
	//enum class ScriptWordType : ScriptIndex
	//{
	//	ESW_assign,		// 赋值
	//	ESW_
	//};

	////! 语句（执行最小单位）
	//struct ScriptWord
	//{
	//	ScriptWordType _type;
	//	ScriptVar _var;
	//};

	//! 代码段（包含单独作用域）
	struct ScriptSegment
	{
		//std::vector<>
		ScriptSegmentType _type;
		ScriptExpr _expr;
		size_t _lineNumber; // 行号
	};
	//! 代码块
	struct ScriptBlock
	{
		std::vector<ScriptSegment> _allSeg;
		std::string _name;
		ScriptVarSpace _varSpaceIiteral;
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

	//! 代码段运行时
	struct ScriptSegmentRT
	{
		//std::
	};

	//! 虚拟机
	class ScriptVM
	{
		friend class ScriptSystem;
	public:
		void Execute(const ScriptBlock& block);
	private:
		// 当前执行代码块
		const ScriptBlock* _block;
		// 名字 -> 变量（变量）
		std::unordered_map<std::string, ScriptVar> _allVar;
		// 实际变量内存
		ScriptVarSpace* _varGlobal;
		std::vector<ScriptVarSpace*> _varLocal;

		void _exec_expr(const ScriptExpr& expr);

		ScriptExprToken _op_add(const std::vector<ScriptExprToken>& vec_var, std::vector<ScriptIndex>& stack_var);
		ScriptExprToken _op_assign(const std::vector<ScriptExprToken>& vec_var, std::vector<ScriptIndex>& stack_var);

		// 获取（新建）变量
		ScriptVar _get_variable(const ScriptExprToken& var0);
	};

	//! 管理器
	class ScriptSystem
	{
	public:
		ScriptBlock Compile(std::string_view src);

		//! 是否操作符
		bool IsOperator(std::string_view str);
		//! 
		int GetOperatorPriority(std::string_view str);

		//! 是否关键字
		bool IsKeyword(std::string_view str);

		

		//! 是否变量
		bool IsVariable(std::string_view str);

		//! 返回token类型
		ScriptExprTokenType GetTokenType(std::string_view str);

		//! 生成表达式token
		ScriptExprToken MakeExprToken(std::string_view str, ScriptBlock& block);

		//! 生成字面量
		ScriptVar MakeLiteral(std::string_view str);

		//! 注册函数
		void RegisterFunction(std::string_view name, ScriptFunction func)
		{
			auto func1 = func;
			ScriptVar var{ func };
			_allVar[std::string{ name }] = var;
		}
		void CopyVariableToVm(ScriptVM& vm)
		{
			vm._allVar = _allVar;
		}

		bool CheckToken(ScriptExprTokenType type);

		//! 字符串转操作符变量
		ScriptOperator String2Operator(std::string_view str);

		//------------------------------------算术运算--------------------------------
		ScriptVar OpAdd(const ScriptVar& v0, const ScriptVar& v1);


		ScriptSystem();
	private:
		// 关键字
		std::unordered_map<std::string_view, int> _allKeyword;
		// 操作符、优先级（越小越优先）
		std::unordered_map<std::string_view, int> _allOperator;
		// 变量空间池
		std::list<ScriptVarSpace*> _listVarSpaceFree;
		// 内置变量
		std::unordered_map<std::string, ScriptVar> _allVar;
	};

	extern ScriptSystem* g_script;
}