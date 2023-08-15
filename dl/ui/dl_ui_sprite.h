/**
* @file		DND.UI.Sprite.ixx
* @brief	UI之精灵
*
*
* @version	1.0
* @author	lveyou
* @date		22-12-16
*
* @note		
*/

export module DND.UI.Sprite;

import DND.Std;
import DND.Type;
import DND.Algorithm;
import DND.Sprite;
import DND.Coor;
import DND.Component;
import DND.System;

export namespace dnd::UI
{

//! ui精灵
class Sprite
{
public:
	enum Mode
	{
		STATIC,//静止不变
		FILL,//拉伸填充
		MOVIE,//电影宽对齐
		CUT,//超出屏幕
	};

	/**
	* @brief 设置额外大小
	* @note size为0表示窗口大小
	*/
	static Sprite* Create(gcSprite spr, const Size& size, Mode mode)
	{
		Sprite* ret = new Sprite; 
		if (!spr->IsOwnCoor())
		{
			Coor* coor = Coor::Create(spr->GetCoor());
			spr->SetCoor(coor, true);
		}
		ret->_spr = spr;
		ret->SetMode(size, mode);
		ret->SetOrder(Z_DEFAULT_UI);
		return ret;
	}

	void Run(const LogicType& lt)
	{
		if (lt.IsRender())
		{
			_spr->Render();
		}
	}

	bool IsPickup()
	{
		return _spr->IsPickup();
	}

	//! 设置绘制顺序
	void SetOrder(float order)
	{
		_spr->SetOrder(order);
	}

	Coor* GetCoor() { return _spr->GetCoor(); }

	void SetMode(const Size& size, Mode mode)
	{
		_size = size;
		_mode = mode;

		Size real_size = Every::Zero(_size) ? g_system->GetWindowSize() : _size;
		

		switch (_mode)
		{
		case STATIC:
			_spr->SetQuad(createQuad(real_size, false));
			break;
		case FILL:
			_spr->SetQuad(createQuad(real_size, false));
			break;
		case MOVIE:
			_spr->SetQuad(createQuad(real_size, false));
			break;
		case CUT:
			_spr->SetQuad(createQuad(real_size, false));
			break;
		default:
			break;
		}
		_cptElemData._hv = Align::HV::LT;
		_cptElemData._size = toVector2(real_size);
	}

	Mode GetMode() { return _mode; }
	Size GetSize() { return _size; }

	Components* GetCpt() { return &_cpt; }
private:
	Sprite():
		_cpt{this}
	{
		_init_cpt();
	}

	gcSprite _spr;
	Size _size;
	Mode _mode;


	Components _cpt;
	Cpt::DeleteThis _cptDeleteThis;
	Cpt::SetOrder _cptSetOrder;
	Cpt::Run _cptRun;
	Cpt::GetCoor _cptGetCoor;
	Cpt::ElementData _cptElemData;

	void _delete_this() { delete this; } 

	void _init_cpt()
	{
		_cptDeleteThis = std::bind(&UI::Sprite::_delete_this, this);
		_cptSetOrder = std::bind(&UI::Sprite::SetOrder, this, std::placeholders::_1);
		_cptRun = std::bind(&UI::Sprite::Run, this, std::placeholders::_1);
		_cptGetCoor = std::bind(&UI::Sprite::GetCoor, this);

		_cpt.PushBack(&_cptDeleteThis);
		_cpt.PushBack(&_cptSetOrder);
		_cpt.PushBack(&_cptRun);
		_cpt.PushBack(&_cptGetCoor);

		_cpt.PushBack(&_cptElemData);
	}

};
}
