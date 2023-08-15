/**
* @file		DND.UI.ListBox.ixx
* @brief	UI之列表框
*
*
* @version	1.0
* @author	lveyou
* @date		22-12-17
*
* @note		
*/

export module DND.UI.ListBox;

import DND.Std;
import DND.Type;
import DND.Algorithm;
import DND.Sprite;
import DND.Text;
import DND.Coor;
import DND.Component;
import DND.Background;
import DND.Math;

export namespace dnd::UI
{

//! ui列表框
class ListBox
{
public:
	/**
	* @brief 创建列表框
	* @param[in] bg 背景
	* @param[in] spr_item 单项背景
	* @param[in] txt_item 单项文本
	* @param[in] spr_over 鼠标经过精灵
	* @param[in] spr_select 选中精灵
	* @note 
	*/
	static ListBox* Create(Background* bg,
		gcSprite spr_item, gcText txt_item,
		gcSprite spr_over, gcSprite spr_select)
	{
		ListBox* ret = new ListBox;
		ret->_bg = bg;
		ret->_item._spr = spr_item;
		ret->_item._txt = txt_item;
		ret->_sprOver = spr_over;
		ret->_sprSelect = spr_select;
	
		ret->_sprOver->AddCoor()->SetParent(ret->_bg->GetCoor());
		ret->_sprSelect->AddCoor()->SetParent(ret->_bg->GetCoor());

		ret->SetOrder(Z_DEFAULT_UI);

		ret->_cptElemData._hv = Align::HV::LT;
		ret->_cptElemData._size = toVector2(ret->_bg->GetSize());
		return ret;
	}

	void Run(const LogicType& lt)
	{
		if (lt.IsUpdate())
		{
			
		}

		if (lt.IsRender())
		{
			//
			_bg->Render();

			//光标选中
			for (Item& item : _allItem)
			{
				if (item._spr->IsPickup())
				{
					_sprOver->GetCoor()->SetPosition(item._txt->GetCoor()->GetPosition());
					_sprOver->Render();
					break;
				}
			}

			for (Item& item : _allItem)
			{
				item._spr->Render();
				item._txt->Render();
			}

			//选中
			if (_cur < _allItem.size())
			{
				Item& item = _allItem[_cur];
				_sprSelect->GetCoor()->SetPosition(item._txt->GetCoor()->GetPosition());
				_sprSelect->Render();
			}
		}
	}

	bool IsPickup()
	{
		return _bg->IsPickup();
	}

	//! 设置绘制顺序
	void SetOrder(float order)
	{
		_bg->SetOrder(order);
		_sprOver->SetOrder(Math::OffsetOrder(order, 0, 0, -2));
		for (Item& item : _allItem)
		{
			item._spr->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
			item._txt->SetOrder(Math::OffsetOrder(order, 0, 0, -3));
		}
		_sprSelect->SetOrder(Math::OffsetOrder(order, 0, 0, -4));
	}

	Coor* GetCoor() { return _bg->GetCoor(); }

	Components* GetCpt() { return &_cpt; }

	~ListBox()
	{
		delete _bg;
	}
private:
	ListBox():
		_cpt{this},
		_cur(-1)
	{
		_init_cpt();
	}

	Background* _bg;
	struct Item
	{
		gcSprite _spr;
		gcText _txt;
	};
	vector<Item> _allItem;
	Item _item;
	gcSprite _sprOver;
	gcSprite _sprSelect;
	size_t _cur;

	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Run _cptRun;
	Cpt::GetCoor _cptGetCoor;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; } 

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&ListBox::_delete_this, this);
		_cptSetOrder = std::bind(&ListBox::SetOrder, this, std::placeholders::_1);
		_cptRun = std::bind(&ListBox::Run, this, std::placeholders::_1);
		_cptGetCoor = std::bind(&ListBox::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptRun);
		_cpt.PushBack(&_cptGetCoor); 
		
		_cpt.PushBack(&_cptElemData);
	}

};
}
