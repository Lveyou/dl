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
			spr->SetQuad(Every::Mul(spr->GetQuad(), 0.1f));

			UI::Sprite* ui_spr = UI::Sprite::Create(spr);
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
			_lbx->SetItemCallback([](UI::Panel* panel, void* p) {
				UI::ButtonSprite* btn_spr = panel->ExGetButtonSprite();
				if (!p)
					btn_spr->SetElementDataRunAble(false);
				else
				{
					btn_spr->SetElementDataRunAble(true);
					std::string& str = *(std::string*)p;
					btn_spr->SetString(str);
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
			_edt = g_ui->CreateEditBoxDefault();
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
	}
	virtual void Render() override
	{
		_btnSprite->Render();
		_btnText->Render();
		_btnScale->Render();

		_lbx->Render();
		_edt->Render();
		_tree->Render();
	}

	~UIGui()
	{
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
};