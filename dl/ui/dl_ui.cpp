#include "ui/dl_ui.h"

namespace dl::UI
{

void Panel::Add(Components* cpts)
{
	//ElementData组件处理
	Cpt::ElementData* ele_data = cpts->Get<Cpt::ElementData>();

	Position offset{};
	if (ele_data)
	{//计算offset
		offset = ele_data->GetOffset();
	}

	//组件处理
	for (AnyType& iter : cpts->GetVectorAny())
	{
		if (auto cpt = iter.Cast<Cpt::GetCoor>())
		{
			Coor* coor = cpt->Call();
			coor->SetParent(_coor);
			if (ele_data)
			{
				coor->SetPosition(_locator.Get(
					Math::CastU(ele_data->_size), offset));
			}
			else
			{
				log_warn0("TODO：暂未处理没有ele_data情况！");
			}

			//if (_bDisableLocator)//禁用定位器，允许用户手动设置位置
			//	coor->DtPosition(offset);
			//else
			//	coor->SetPosition(_locator.Get() + offset);
		}
		else if (auto cpt = iter.Cast<Cpt::SetOrder>())
		{
			cpt->Call(_order);
		}
		else if (auto cpt = iter.Cast<Panel*>())
		{
			*cpt = this;
		}
	}


	//元素是 spr
	/*if (auto cpt = cpts->Cast<Sprite>())
	{
		_add_sprite(cpt);
	}*/



	_ele.push_back(cpts);
}

void Panel::Add(std::string_view json_path)
{
	std::ifstream ifs;
	if (!File::GetFile(json_path, ifs))
	{
		log_err("json文件并不存在：{}", json_path);
		return;
	}
	json j = json::parse(ifs);
	for (auto& iter : j)
	{
		std::string type;
		std::string str;
		Json::Get(iter, "type", type);
		Json::Get(iter, "string", str);
		//解析type
		std::vector<std::string> vec_type = String::Split(type, '.');
		if (vec_type.size() != 2)
		{
			log_err0("元素的type应该有两个字段！");
			continue;
		}
		ElementType ele_type = String2ElementType(vec_type[0]);
		if (ele_type == ElementType::UNKNOWN)
			continue;
		if (ele_type == ElementType::BUTTON)
		{
			ButtonSprite* btn = g_ui->CreateButtonSprite(vec_type[1]);
			btn->SetString(lang(str));
			Add(btn->GetCpt());
		}

		//debug(type + str);
	}
}

void Panel::Run(const LogicType& lt)
{

	if (lt.IsUpdate())
	{
		_bUpdate = true;
		if (_bNeedRefreshPos)
		{
			_bNeedRefreshPos = false;

			_refresh_pos((*_node->_parent)->GetSize());
		}
	}

	if (lt.IsRender())
	{
		_bRender = true;
		/*if (_bg)
		{
			_bg->_spr->Render();
		}*/
	}

	for (auto& iter : _ele)
	{
		if (auto cpt = iter->Get<Cpt::Run>())
		{
			cpt->Call(lt);


			//如果自己是radio且打开，则将其它radio变为非open
			if (UI::ButtonBase* c = iter->Cast<UI::ButtonBase>())
			{
				if (c->GetMode() == UI::ButtonBase::Mode::RADIO
					&& c->IsOpen())
				{
					for (auto& iter1 : _ele)
					{
						if (iter1 != iter)
						{
							UI::ButtonBase* c1 = iter1->Cast<UI::ButtonBase>();
							if (c1 && c1->GetMode() == UI::ButtonBase::Mode::RADIO)
							{
								c1->SetOpen(false);
							}
						}
					}
				}
			}
		}
	}
}

void Panel::_refresh_pos(const Size& size)
{
	_coor->SetPosition(_posPixel + _posScale * size);
}

dnd::UI::Text* Manager::CreateText(string_view name)
{
	auto iter = _allText.find(string{ name });
	if (iter == _allText.end())
	{
		debug_err(format("UI::Text不存在，请使用Register注册：{}", name));
		return UI::Text::Create(g_factory->CreateTextDefault());
	}
	return iter->second->Clone();
}


dnd::gcText Manager::CreateTextOnly(string_view name)
{
	auto iter = _allText.find(string{ name });
	if (iter == _allText.end())
	{
		debug_err(format("UI::Text不存在，请使用Register注册：{}", name));
		return g_factory->CreateTextDefault();
	}
	return g_factory->CloneText(iter->second->GetText());
}


dnd::MsgBox* Manager::CreateMsgBox(string_view name)
{
	auto iter = _allMsgBox.find(string{ name });
	if (iter == _allMsgBox.end())
	{
		debug_err(format("MsgBox不存在，请使用Register注册：{}", name));
		return CreateMsgBoxDefault();
	}
	return iter->second->Clone();
}

dnd::UI::ButtonSprite* Manager::CreateButtonSprite(string_view name)
{
	auto iter = _allBtnSprite.find(string{ name });
	if (iter == _allBtnSprite.end())
	{
		debug_err(format("ButtonSprite不存在，请使用Register注册：{}", name));
		return CreateButtonSpriteDefault();
	}
	return iter->second->Clone();
}

dnd::Background* Manager::CreateBackground(string_view name)
{
	auto iter = _allBackground.find(string{ name });
	if (iter == _allBackground.end())
	{
		debug_err(format("Background不存在，请使用Register注册：{}", name));
		return CreateBackgroundDefault();
	}
	return iter->second->Clone();
}

dnd::MsgBox* Manager::CreateMsgBoxDefault()
{
	Background* bg = CreateBackgroundDefault();
	bg->SetExtra({ 32,32 });
	bg->SetOffset({ -16, -16 });
	ButtonSprite* btn = CreateButtonSpriteDefault(ButtonStyle::NORMAL);
	ButtonSprite* btn_close = CreateButtonSpriteDefault(ButtonStyle::CLOSE);

	MsgBox* ret = MsgBox::Create(
		bg,
		g_factory->CreateTextDefault(),
		g_factory->CreateTextDefault(),
		btn, btn_close, 32.0f
	);
	return ret;
}

dnd::UI::ButtonSprite* Manager::CreateButtonSpriteDefault(ButtonStyle style)
{
	//34/55 约等于 0.618
	Position size{ 32, 32 };
	switch (style)
	{
	case ButtonStyle::SMALL:
		size = { 28, 17 };
		break;
	case ButtonStyle::NORMAL:
		size = { 55, 34 };
		break;
	case ButtonStyle::LARGE:
		size = { 110, 78 };
		break;
	case ButtonStyle::CLOSE:
		size = { 24, 24 };
		break;
	}

	vector<gcSprite> mul_spr;
	mul_spr.resize(3);
	for (size_t i = 0; i < 3; ++i)
	{
		mul_spr[i] = g_factory->CreateSpriteDefault();
		mul_spr[i]->SetQuad(createQuad(size, true));
	}
	mul_spr[0]->SetColor(ColorDef::WHITE);
	mul_spr[1]->SetColor(ColorDef::GREEN);
	mul_spr[2]->SetColor(ColorDef::BLUE);
	ButtonSprite* ret = ButtonSprite::Create(mul_spr);
	return ret;
}

dnd::Background* Manager::CreateBackgroundDefault()
{
	Background* ret = Background::Create();
	gcSprite spr = g_factory->CreateSpriteDefault();
	spr->SetColor(ColorDef::GRAY);
	ret->Set(spr);
	return ret;
}

void Manager::Register(string_view json_path)
{
	ifstream ifs;
	if (!g_file->GetFile(json_path, ifs))
	{
		debug_err(format("json文件并不存在：{}", json_path));
		return;
	}
	json j = json::parse(ifs);
	RegKey key;

	//类型名字检查
	string type;
	json_get(j, "type", type);
	if (type.empty())
	{
		debug_err(format_empty("必须含有type字段！例如text"));
		return;
	}
	json_get(j, "name", key._name);
	if (key._name.empty())
	{
		debug_err(format_empty("必须含有name字段！例如normal"));
		return;
	}
	key._type = String2ElementType(type);
	if (key._type == ElementType::UNKNOWN)
		return;

	key._json = string{ json_path };
	_allReg.push_back(key);
}

void Manager::_reg_background(json& j, const string& name)
{
	if (_allBackground.contains(name))
	{
		debug_err(format("name错误（不能为空，或重复）：{}", name));
		return;
	}
	Background* bg = nullptr;
	string spr;
	string spr9;
	json_get(j, "spr", spr);
	json_get(j, "spr9", spr9);

	if (!spr.empty())
	{
		gcSprite p_spr = g_factory->CreateSprite(spr);
		bg = Background::Create();
		bg->Set(p_spr);
	}
	else if (!spr9.empty())
	{
		Sprite9* p_spr9 = Sprite9::Create(spr9);
		bg = Background::Create();
		bg->Set(p_spr9);
	}

	if (bg)
	{
		Point extra;
		if (json_get(j, "extra", extra))
			bg->SetExtra(extra);
		Point offset;
		if (json_get(j, "offset", offset))
			bg->SetOffset(offset);

		_allBackground[name] = bg;
		debug_msg(format("成功注册一个Background：{}", name));
	}
	else
	{
		debug_msg(format("没有有效的字段：{}（spr、spr9）", name));
	}
}

void Manager::_reg_text(json& j, const string& name)
{
	if (_allText.contains(name))
	{
		debug_err(format("name错误（不能为空，或重复）：{}", name));
		return;
	}

	string color;
	string color_o;
	string color_s;
	string anchor;
	size_t id;
	unsigned size;
	string str;
	optional<Color> opt_color;
	optional<Color> opt_color_o;
	optional<Color> opt_color_s;
	Align::HV hv;

	//id、大小、颜色
	json_get(j, "id", id);
	if (id >= g_factory->GetFontSize())
	{
		debug_err(format("id越界：{}", id));
		return;
	}
	json_get(j, "size", size);
	json_get(j, "string", str);

	//颜色
	if (json_get(j, "color", color))
		opt_color = g_factory->GetColor(color);
	if (json_get(j, "color_o", color_o))
		opt_color_o = g_factory->GetColor(color_o);
	if (json_get(j, "color_s", color_s))
		opt_color_s = g_factory->GetColor(color_s);

	//对齐
	if (json_get(j, "anchor", anchor))
	{
		hv = Align::Direction2HV(Align::Anchor2Direction(anchor));
	}

	gcText txt = g_factory->CreateText(id, size);
	if (opt_color.has_value())
		txt->SetColor(opt_color.value());
	if (opt_color_o.has_value())
		txt->SetColor(opt_color_o.value(), TextParam::OUTLINE);
	if (opt_color_s.has_value())
		txt->SetColor(opt_color_s.value(), TextParam::SHADOW);

	txt->SetString(str);
	UI::Text* ret = UI::Text::Create(txt);
	ret->SetElementData(hv);

	_allText[name] = ret;
	debug_msg(format("成功注册一个Text：{}", name));
}

void Manager::_reg_button(json& j, const string& name)
{
	if (_allBtnSprite.contains(name))
	{
		debug_err(format("name错误（不能为空，或重复）：{}", name));
		return;
	}

	string style;
	string mode;
	string spr;
	string txt;

	json_get(j, "style", style);
	json_get(j, "mode", mode);
	json_get(j, "spr", spr);
	json_get(j, "txt", txt);

	if (style == "sprite")
	{
		vector<gcSprite> mul_spr = g_factory->CreateSpriteMulti(spr);
		ButtonSprite* btn = ButtonSprite::Create(mul_spr);
		if (!txt.empty())
		{
			gcText p_txt = CreateTextOnly(txt);
			btn->AddText(p_txt, {}, {});
		}
		//mode
		if (mode == "switch")
			btn->SetMode(UI::ButtonBase::Mode::SWITCH);
		else if (mode == "radio")
			btn->SetMode(UI::ButtonBase::Mode::RADIO);

		_allBtnSprite[name] = btn;
		debug_msg(format("成功注册一个ButtonSprite：{}", name));
	}
	else
	{
		debug_err(format("style未知：{}", style));
		return;
	}

}

void Manager::_reg_msg_box(json& j, const string& name)
{
	if (_allMsgBox.contains(name))
	{
		debug_err(format("name错误（不能为空，或重复）：{}", name));
		return;
	}

	string bg;
	string txtTitle;
	string txt;
	string btn;
	string btnClose;
	real dxBtn;

	json_get(j, "bg", bg);
	json_get(j, "txt_title", txtTitle);
	json_get(j, "txt", txt);
	json_get(j, "btn", btn);
	json_get(j, "btn_close", btnClose);
	json_get(j, "dx_btn", dxBtn);

	Background* p_bg = CreateBackground(bg);
	MsgBox* msg_box = MsgBox::Create(
		p_bg,
		CreateTextOnly(txtTitle),
		CreateTextOnly(txt),
		CreateButtonSprite(btn),
		CreateButtonSprite(btnClose),
		dxBtn);

	_allMsgBox[name] = msg_box;
	debug_msg(format("成功注册一个MsgBox：{}", name));
}

void Manager::RegisterEnd()
{
	_allReg.sort();

	for (RegKey& key : _allReg)
	{
		ifstream ifs;
		if (!g_file->GetFile(key._json, ifs))
		{
			debug_err(format("json文件并不存在：{}", key._json));
			return;
		}
		json j = json::parse(ifs);

		switch (key._type)
		{
		case ElementType::BACKGROUND:
			_reg_background(j, key._name);
			break;
		case ElementType::TEXT:
			_reg_text(j, key._name);
			break;
		case ElementType::BUTTON:
			_reg_button(j, key._name);
			break;
		case ElementType::MSG_BOX:
			_reg_msg_box(j, key._name);
			break;
		default:
			dnd_assert(0);
			break;
		}
	}
}

void Manager::RegisterAll(std::string_view path)
{
	std::vector<std::string> all_file;
	File::GetPathFileAll(path, all_file, ".json");
	for (auto& iter : all_file)
	{
		Register(iter);
	}
	RegisterEnd();
}

}


