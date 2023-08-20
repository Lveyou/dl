#include "ui/dl_ui_panel.h"

#include "io/dl_file.h"
#include "ui/dl_ui_manager.h"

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
	std::ifstream ifs = File::Get(json_path);
	if (!ifs.is_open())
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

void Panel::SetLocator(std::string_view name)
{
	SetLocator(g_ui->CreateLocator(name));
}

void Panel::Update()
{
	_bUpdate = true;
	if (_bNeedRefreshPos)
	{
		_bNeedRefreshPos = false;

		_refresh_pos((*_node->_parent)->GetSize());
	}
	for (Components* comps : _ele)
	{
		Cpt::Update* cpt = comps->Get<Cpt::Update>();
		if(!cpt)
			continue;
		cpt->Call();

		//如果自己是radio且打开，则将其它radio变为非open
		if (UI::ButtonBase* c = comps->Cast<UI::ButtonBase>())
		{
			if (c->GetMode() == UI::ButtonBase::Mode::RADIO
				&& c->IsOpen())
			{
				for (Components* comps1 : _ele)
				{
					if (comps1 != comps)
					{
						UI::ButtonBase* c1 = comps1->Cast<UI::ButtonBase>();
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

void Panel::Render()
{
	_bRender = true;
	/*if (_bg)
		{
			_bg->_spr->Render();
		}*/

	for (Components* comps : _ele)
	{
		Cpt::Render* cpt = comps->Get<Cpt::Render>();
		if (!cpt)
			continue;
		cpt->Call();
	}
}

void Panel::_refresh_pos(const Size& size)
{
	_coor->SetPosition(_posPixel + _posScale * toPosition(size));
}

}



