#include "dl_script.h"

#include <cassert>

#include "io/dl_log.h"

namespace dl
{
	enum class ScriptLogType
	{
		E_info,
		E_err,		// 用户错误
		E_damage,	// 引擎bug
		E_compile,
	};

	void dl_script_print(ScriptLogType type, std::string_view str)
	{
		switch (type)
		{
		case dl::ScriptLogType::E_info:
			log_msg("dl_script:【提示】 {}", str);
			break;
		case dl::ScriptLogType::E_err:
			log_warn("dl_script:【错误】 {}", str);
			break;
		case dl::ScriptLogType::E_damage:
			log_err("dl_script:【严重错误】 {}", str);
			break;
		case dl::ScriptLogType::E_compile:
			log_err("dl_script:【编译错误】 {}", str);
			break;
		default:
			assert(0);
			break;
		}
	}
	void dl_script_damage(std::string_view str)
	{
		log_err("dl_script:【严重错误】{}", str);
	}
#define dl_script_err log_err

	ScriptBlock ScriptSystem::Compile(std::string_view src)
	{
		ScriptBlock ret;


	}

	void ScriptVM::Execute(const ScriptBlock& block)
	{
		dl_script_print(ScriptLogType::E_info, fmt::format("开始执行代码块：{}", block._name));

		size_t cur = 0;
		while (cur < block._allSeg.size())
		{
			const ScriptSegment& seg = block._allSeg[cur];
			switch (seg._type)
			{
			case ScriptSegmentType::E_expr:
				_exec_expr(seg._expr);
				break;
			case ScriptSegmentType::E_if:
				break;
			case ScriptSegmentType::E_ifelse:
				break;
			case ScriptSegmentType::E_else:
				break;
			case ScriptSegmentType::E_while:
				break;
			case ScriptSegmentType::E_for:
				break;
			default:
				dl_script_print(ScriptLogType::E_damage, fmt::format("未知代码段类型：{}行，{}", seg._lineNumber, seg._type));
				return;
			} 
		}
	}

	/*switch (seg._expr._op)
	{
	case ScriptExprOperator::E_add:
		break;
	case ScriptExprOperator::E_sub:
		break;
	case ScriptExprOperator::E_mul:
		break;
	case ScriptExprOperator::E_div:
		break;
	default:
		dl_script_print(ScriptLogType::E_compile, fmt::format("未知操作符：{}", block._name));
		break;
	}*/
	void ScriptVM::_exec_expr(const ScriptExpr& expr)
	{
		const std::vector<ScriptVar>& vec_var = expr._allVar;
		std::stack<size_t> stack_var;
		ScriptVar var_ret;


		for (size_t i = 0; i < vec_var.size(); ++i)
		{
			const ScriptVar& var = vec_var[i];
			if (var._type == ScriptVarType::E_operator)
			{
				ScriptOperator& op = _get_var_operator(var);
				switch (op)
				{
				case ScriptOperator::E_add:
					var_ret = _op_add(vec_var, stack_var);
					break;
				case ScriptOperator::E_sub:
					break;
				case ScriptOperator::E_mul:
					break;
				case ScriptOperator::E_div:
					break;
				default:
					dl_script_print(ScriptLogType::E_damage, fmt::format("未知操作符：{}", (int)op));
					break;
				}
			}
		}
	}

	constexpr ScriptIndex

	ScriptVar ScriptVM::_op_add(const std::vector<ScriptVar>& vec_var, std::stack<size_t>& stack_var)
	{
		if (stack_var.size() < 2)
		{
			dl_script_print(ScriptLogType::E_damage, fmt::format("操作数量不匹配：add，{}", 2));
			return { ScriptVarType::E_null };
		}
		ScriptIndex v0 = stack_var.top();
		stack_var.pop();
		ScriptIndex v1 = stack_var.top();
		stack_var.pop();

		const ScriptVar& var0 = vec_var[v0];
		const ScriptVar& var1 = vec_var[v1];

		if (var0._type != var1._type)
		{
			dl_script_print(ScriptLogType::E_damage, fmt::format("操作类型不匹配：add，{}, {}", var0._type, var1._type));
			stack_var.push(-1);
			return { ScriptVarType::E_null };
		}

		ScriptVar ret;
		ret._type = var0._type;
		ret._index = (ScriptIndex)-1;
		return ret;
	}

}
