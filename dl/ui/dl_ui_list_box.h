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
#pragma once

namespace dl::UI
{

//! ui列表框
class ListBox
{
public:
	/**
	* @brief 创建列表框
	* @param[in] bg 背景
	* @param[in] panel 元素模板
	* @note 背景用于裁剪
	*/
	static ListBox* Create(Background* bg, Panel* item)
	{
		ListBox* ret = new ListBox;
		ret->_bg = bg;
		ret->_item = item;

		ret->SetOrder(Z_DEFAULT_UI);

		ret->_cptElemData._hv = Align::LT;
		ret->_cptElemData._size = toPosition(ret->_bg->GetSize());
		return ret;
	}

	void Update()
	{

	}

	void Render()
	{
		//
		_bg->Render();

		//光标选中
		for (Panel* panel : _allItem)
		{
			if (panel->IsPickup())
			{
				/*_sprOver->GetCoor()->SetPosition(panel->GetPosition());
				_sprOver->Render();*/
				break;
			}
		}

		for (Panel* panel : _allItem)
		{
			panel->Render();
		}

		//选中
		if (_cur < _allItem.size())
		{
			Panel* panel = _allItem[_cur];
			/*_sprSelect->GetCoor()->SetPosition(panel->GetPosition());
			_sprSelect->Render();*/
		}
	}

	Panel* PushBackItem()
	{
		_allItem.push_back(_item->Clone());
		return _allItem.back();
	}

	bool IsPickup()
	{
		return _bg->IsPickup();
	}

	//! 设置绘制顺序
	void SetOrder(float order)
	{
		_bg->SetOrder(order);
		//_sprOver->SetOrder(Math::OffsetOrder(order, 0, 0, -2));
		_item->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		for (Panel* panel : _allItem)
		{
			panel->SetOrder(Math::OffsetOrder(order, 0, 0, -1));
		}
		//_sprSelect->SetOrder(Math::OffsetOrder(order, 0, 0, -4));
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
		_bg{nullptr},
		_cur{-1_zu}
	{
		_init_cpt();
	}

	Coor* _coor;
	std::vector<Panel*> _allItem;
	Panel* _item; // 模板
	Background* _bg;
	size_t _cur;

	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Update _cptUpdate;
	Cpt::Render _cptRender;
	Cpt::GetCoor _cptGetCoor;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; } 

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&ListBox::_delete_this, this);
		_cptSetOrder = std::bind(&ListBox::SetOrder, this, std::placeholders::_1);
		_cptUpdate = std::bind(&ListBox::Update, this);
		_cptRender = std::bind(&ListBox::Render, this);
		_cptGetCoor = std::bind(&ListBox::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptUpdate);
		_cpt.PushBack(&_cptRender);
		_cpt.PushBack(&_cptGetCoor); 
		
		_cpt.PushBack(&_cptElemData);
	}

};
}
