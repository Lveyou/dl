#include "dl_as_register.h"

#include <unordered_map>
#include <scriptstdstring/scriptstdstring.h>
#include <scriptbuilder/scriptbuilder.h>

#include "dl_as.h"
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
	static void StringView_constructString(std::string_view* mem, 
		const std::string& str)
	{
		new(mem) std::string_view(str);
	}

	void as_register_base(AngelScript* as)
	{
		asIScriptEngine* eng = as->GetEngine();
		int r = -1;
		// 设置消息回调
		r = eng->SetMessageCallback(asFUNCTION(as_message_callback), 0, asCALL_CDECL);
		assert(r >= 0);

		// 注册 string
		RegisterStdString(eng);

		r = eng->RegisterObjectType("string_view", sizeof(std::string_view),
			asOBJ_VALUE | asOBJ_POD | asGetTypeTraits<std::string_view>()); assert(r >= 0);
		r = eng->RegisterObjectBehaviour("string_view", asBEHAVE_CONSTRUCT, "void f(const string &in)",
			asFUNCTION(StringView_constructString), asCALL_CDECL_OBJFIRST); assert(r >= 0);

		// 注册 print
		r = eng->RegisterGlobalFunction("void print(const string &in)",
			asFUNCTION(as_print), asCALL_CDECL); assert(r >= 0);
	}
	void as_register_ui(AngelScript* as)
	{
#ifndef DL_DISABLE_RENDER
		asIScriptEngine* eng = as->GetEngine();
		int r = -1;
		r = eng->SetDefaultNamespace("UI"); assert(r >= 0);
		r = as->RegisterPointer("Manager"); assert(r >= 0);
		r = as->RegisterPointer("Panel"); assert(r >= 0);
		r = as->RegisterPointer("Text"); assert(r >= 0);
		r = as->RegisterPointer("ListBox"); assert(r >= 0);

		// Manager
		r = eng->RegisterObjectMethod("Manager", "Text@ CreateTextDefault()",
			asMETHOD(UI::Manager, CreateTextDefault), asCALL_THISCALL); assert(r >= 0);
		r = eng->RegisterObjectMethod("Manager", "ListBox@ CreateListBoxDefault()",
			asMETHOD(UI::Manager, CreateListBoxDefault), asCALL_THISCALL); assert(r >= 0);
		/*r = eng->RegisterObjectMethod("Manager", "Panel@ CreatePanel(Panel@ = null)",
			asMETHOD(UI::Manager, CreatePanel), asCALL_THISCALL); assert(r >= 0);*/
		r = eng->RegisterObjectMethod("Manager", "Panel@ CreatePanel()",
			asMETHODPR(UI::Manager, CreatePanel, (), UI::Panel*), asCALL_THISCALL); assert(r >= 0);
		// Panel
		r = eng->RegisterObjectMethod("Panel", "void Add(Text@)",
			asMETHODPR(UI::Panel, Add, (UI::Text*), void), asCALL_THISCALL); assert(r >= 0);
		// Text
		r = eng->RegisterObjectMethod("Text", "void SetString(string_view)",
			asMETHODPR(UI::Text, SetString, (std::string_view), void), asCALL_THISCALL); assert(r >= 0);

		r = eng->SetDefaultNamespace(""); assert(r >= 0);
		r = eng->RegisterGlobalProperty("UI::Manager@ g_ui", &g_ui); assert(r >= 0);
#endif
	}

}