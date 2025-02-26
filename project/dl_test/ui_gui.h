#pragma once

#include <dl_ui.h>
using namespace dl;

class UIGui : public UI::Scene
{
public:
	UIGui()
	{
		_coor = Coor::Create();

		// 单独使用
		{
			unsigned l = 60;
			gcSprite spr0 = g_factory->CreateSprite("gamepad_a", 0);
			spr0->SetQuad(createQuad(Size{ l, l }, true));
			gcSprite spr1 = g_factory->CreateSprite("gamepad_a", 1);
			spr1->SetQuad(createQuad(Size{ l, l }, true));
			gcSprite spr2 = g_factory->CreateSprite("gamepad_a", 2);
			spr2->SetQuad(createQuad(Size{ l, l }, true));

			_btnSprite = UI::ButtonSprite::Create({
				spr0, spr1, spr2 });
			//_btnSprite->SetString("panda");
		}
		{
			_btnText = UI::ButtonTextColor::Create(
				g_factory->CreateText(0, 32), {}, {});
			_btnText->SetString("button");
		}
		{
			UI::Panel* panel = g_ui->CreatePanel();
			panel->SetLocator(createLocatorZero());

			gcSprite spr = g_factory->CreateSprite("panda");
			UI::Sprite* ui_spr = UI::Sprite::Create(spr);
			ui_spr->SetMode(UI::Sprite::AutoSize::NONE, UI::Sprite::FillMode::RATIO_MOVIE);
			ui_spr->SetSize({ 200,200 });
			ui_spr->SetElementData(Align::CC);
			panel->Add(ui_spr);
			UI::Text* ui_txt = g_ui->CreateTextDefault();
			ui_txt->SetString("panda");
			ui_txt->SetElementData(Align::CC);
			panel->Add(ui_txt);

			_btnScale = UI::ButtonScale::Create(panel);
		}

		{
			_lbx = g_ui->CreateListBoxDefault();
			_lbx->SetItemCallback([](UI::Panel* item, Value v) {
				UI::ButtonSprite* btn_spr = item->ExGetButtonSprite();
				if (!v)
					btn_spr->SetElementDataRunAble(false);
				else
				{
					btn_spr->SetElementDataRunAble(true);
					btn_spr->SetString(v.ToString());
				}
				});
			_lbx->SetScrollK(1);
			static std::vector<std::string> vec_str;
			for (std::size_t i = 0; i < 20; ++i)
			{
				vec_str.push_back(fmt::format("lbx________{}", i));
			}
			_lbx->SetItemData(vec_str);
		}
		{
			_edt = g_ui->CreateEditBoxDefault(false);
			_edt->GetText()->SetFontSize(8);
			_edt->SetString("ASCII 由电报码发展而来。第一版标准发布于1963年 ，1967年经历了一次主要修订[5][6]，最后一次更新则是在1986年，至今为止共定义了128个字符；其中33个字符无法显示（一些终端提供了扩展，使得这些字符可显示为诸如笑脸、扑克牌花式等8-bit符号），且这33个字符多数都已是陈废的控制字符。控制字符的用途主要是用来操控已经处理过的文字。在33个字符之外的是95个可显示的字符。用键盘敲下空白键所产生的空白字符也算1个可显示字符（显示为空白）。");
		}
		{
			_tree = g_ui->CreateTreeDefault();
			NTree<std::string> tree;
			tree.Add("真兽亚纲", {});

			tree.Add("灵长目", "真兽亚纲");
			tree.Add("猴科", "灵长目");
			tree.Add("人科", "灵长目");
			tree.Add("大猩猩", "人科");

			tree.Add("食肉目", "真兽亚纲");
			tree.Add("犬科", "食肉目");
			tree.Add("拉布拉多", "犬科");
			tree.Add("猫科", "食肉目");
			tree.Add("熊科", "食肉目");

			tree.Add("偶蹄目", "真兽亚纲");
			tree.Add("猪科", "偶蹄目");
			tree.Add("鹿科", "偶蹄目");
			tree.Add("牛科", "偶蹄目");


			UI::Tree::CbSetContent<std::string> cb = [](UI::Panel* p, const std::string& str) {
				p->ExGetButtonSprite()->SetString(str);
				};
			_tree->Refresh(tree, cb);
		}
		{
			_menu = g_ui->CreateMenuDefault();
			UI::MenuData data;
			{
				UI::MenuTop& top = data.AddTop();
				top.SetString("文件");
			}
			{
				UI::MenuTop& top = data.AddTop();
				top.SetString("编辑");
			}
			{
				UI::MenuTop& top = data.AddTop();
				top.SetString("视图");
			}
			{
				UI::MenuTop& top = data.AddTop();
				top.SetString("关于");
			}
			_menu->Refresh(data);
		}
		Float dx = 200.0_f;
		_btnSprite->GetCoor()->SetParent(_coor);
		_btnSprite->GetCoor()->SetPosition({ 0, 0 });
		_btnText->GetCoor()->SetParent(_coor);
		_btnText->GetCoor()->SetPosition({ dx, 0 });
		_btnScale->GetCoor()->SetParent(_coor);
		_btnScale->GetCoor()->SetPosition({ dx * 2, 0 });

		Float dy = 60.0_f;
		_lbx->GetCoor()->SetParent(_coor);
		_lbx->GetCoor()->SetPosition({ 0, dy });
		_edt->GetCoor()->SetParent(_coor);
		_edt->GetCoor()->SetPosition({ dx, dy });
		_tree->GetCoor()->SetParent(_coor);
		_tree->GetCoor()->SetPosition({ dx * 2, dy });
		_menu->GetCoor()->SetParent(_coor);
		_menu->GetCoor()->SetPosition({0, dy * 3 });
	}

	virtual void Update() override
	{
		_coor->SetPosition(POS_CONTENT * g_ui->GetScale());
		_coor->SetScale(g_ui->GetScale());

		_btnSprite->Update();
		_btnText->Update();
		_btnScale->Update();

		_lbx->Update();
		_edt->Update();
		_tree->Update();
		_menu->Update();
	}
	virtual void Render() override
	{
		_btnSprite->Render();
		_btnText->Render();
		_btnScale->Render();

		_lbx->Render();
		_edt->Render();
		_tree->Render();
		_menu->Render();
	}

	~UIGui()
	{
		delete _menu;
		delete _btnSprite;
		delete _btnText;
		delete _btnScale;
		delete _tree;
		delete _edt;
		delete _lbx;
		delete _coor;
	}
private:
	//! 不使用panel，单独使用
	Coor* _coor;

	UI::ButtonSprite* _btnSprite;
	UI::ButtonTextColor* _btnText;
	UI::ButtonScale* _btnScale;
	UI::ListBox* _lbx;
	UI::EditBox* _edt;
	UI::Tree* _tree;
	UI::Menu* _menu;
};