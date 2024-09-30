#include "dl_as_register.h"

#include <unordered_map>
#include <scriptstdstring/scriptstdstring.h>
#include <scriptbuilder/scriptbuilder.h>

#include "dl_io.h"
#include "ui/dl_ui_manager.h"

#include <scriptstdstring/scriptstdstring.cpp>
#include <scriptbuilder/scriptbuilder.cpp>

namespace dl
{
	void as_print(const std::string& msg)
	{
		log_msg0(msg);
	}
	void as_message_callback(const asSMessageInfo* msg, void* param)
	{
		if (msg->type == asMSGTYPE_WARNING)
			log_warn("{}({},{}): {}", msg->section, msg->row, msg->col, msg->message);
		else if (msg->type == asMSGTYPE_INFORMATION)
			log_info("{}({},{}): {}", msg->section, msg->row, msg->col, msg->message);
		else
			log_err("{}({},{}): {}", msg->section, msg->row, msg->col, msg->message);
	}

	void as_register_base(asIScriptEngine* eng)
	{
		int r = -1;
		// 设置消息回调
		r = eng->SetMessageCallback(asFUNCTION(as_message_callback), 0, asCALL_CDECL);
		assert(r >= 0);

		// 注册 std::string
		RegisterStdString(eng);

		// 注册 print
		r = eng->RegisterGlobalFunction("void print(const string &in)",
			asFUNCTION(as_print), asCALL_CDECL); assert(r >= 0);
	}
	void as_register_ui(asIScriptEngine* eng)
	{
		int r = -1;
		r = eng->SetDefaultNamespace("UI"); assert(r >= 0);
		r = eng->RegisterObjectType("Manager", 0, asOBJ_REF | asOBJ_NOCOUNT); assert(r >= 0);
		r = eng->RegisterObjectType("Panel", 0, asOBJ_REF | asOBJ_NOCOUNT); assert(r >= 0);
		r = eng->RegisterObjectType("Text", 0, asOBJ_REF | asOBJ_NOCOUNT); assert(r >= 0);
		r = eng->RegisterObjectType("ListBox", 0, asOBJ_REF | asOBJ_NOCOUNT); assert(r >= 0);

		r = eng->RegisterObjectMethod("Manager", "Text@ CreateTextDefault()",
			asMETHOD(UI::Manager, CreateTextDefault), asCALL_THISCALL); assert(r >= 0);
		r = eng->RegisterObjectMethod("Manager", "ListBox@ CreateListBoxDefault()",
			asMETHOD(UI::Manager, CreateListBoxDefault), asCALL_THISCALL); assert(r >= 0);
		r = eng->RegisterObjectMethod("Manager", "Panel@ CreatePanel()",
			asMETHOD(UI::Manager, CreatePanel), asCALL_THISCALL); assert(r >= 0);
		r = eng->RegisterObjectMethod("Manager", "Panel@ CreatePanel(Panel@)",
			asMETHOD(UI::Manager, CreatePanel), asCALL_THISCALL); assert(r >= 0);

		r = eng->SetDefaultNamespace(""); assert(r >= 0);
		r = eng->RegisterGlobalProperty("UI::Manager@ g_ui", &g_ui); assert(r >= 0);
	}

}