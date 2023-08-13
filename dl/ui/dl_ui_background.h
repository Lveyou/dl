/**
* @file		dl_ui_background.h
* @brief	作为绘图背景
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-11
*
* @note		可以为只有大小、精灵、9图精灵等
*/
#pragma once

namespace dl
{
//! 绘图背景
class Background
{
public:
	static Background* Create()
	{
		Background* ret = new Background;
		return ret;
	}

	Background* Clone()
	{
		Background* ret = new Background;
		size_t i = _ui.index();
		if (i == 0)
			ret->Set(g_factory->CloneSprite(get<gcSprite>(_ui)));
		else if (i == 1)
			ret->Set(get<Sprite9*>(_ui)->Clone());
		ret->_extraSize = _extraSize;
		ret->_offset = _offset;
		return ret;
	}

	void Set(gcSprite spr)
	{
		if (!spr->IsOwnCoor())
		{//为精灵添加一个独立的Coor
			Coor* coor = Coor::Create(spr->GetCoor());
			spr->SetCoor(coor, true);
		}
		_ui = spr;
	}
	void Set(Sprite9* spr9)
	{
		_ui = spr9;
	}

	Size GetSize()
	{
		Size size;
		size_t i = _ui.index();
		if (i == 0)
			size = Math::CastU(get<gcSprite>(_ui)->GetSize());
		else if (i == 1)
			size = get<Sprite9*>(_ui)->GetSize();
		return Math::CastU(toPoint(size) + _extraSize);
	}

	void SetSize(const Size& size)
	{
		size_t i = _ui.index();
		if (i == 0)
			get<gcSprite>(_ui)->SetQuad(createQuad(size, false));
		else if (i == 1)
			get<Sprite9*>(_ui)->SetRect(createRect(size));
	}
	/**
	* @brief 设置偏移
	*/
	void SetOffset(const Point& offset)
	{
		_offset = offset;
	}
	Point GetOffset()
	{
		return _offset;
	}
	/**
	* @brief 设置额外大小
	* @note 一般来说还要设置偏移，以居中
	*/
	void SetExtra(const Point& extra)
	{
		_extraSize = extra;
	}
	Point GetExtra()
	{
		return _extraSize;
	}


	Coor* GetCoor()
	{
		size_t i = _ui.index();
		if (i == 0)
			return get<gcSprite>(_ui)->GetCoor();
		else if (i == 1)
			return get<Sprite9*>(_ui)->GetCoor();
	}

	bool IsPickup()
	{
		size_t i = _ui.index();
		if (i == 0)
			return get<gcSprite>(_ui)->IsPickup();
		else if (i == 1)
			return get<Sprite9*>(_ui)->IsPickup();
	}

	void Render()
	{
		size_t i = _ui.index();
		if (i == 0)
			get<gcSprite>(_ui)->Render();
		else if (i == 1)
			get<Sprite9*>(_ui)->Render();
	}

	void SetOrder(float order)
	{
		size_t i = _ui.index();
		if (i == 0)
			get<gcSprite>(_ui)->SetOrder(order);
		else if (i == 1)
			get<Sprite9*>(_ui)->SetOrder(order);
	}

	void SetUI(bool ui)
	{
		size_t i = _ui.index();
		if (i == 0)
			get<gcSprite>(_ui)->SetUI(ui);
		else if (i == 1)
			get<Sprite9*>(_ui)->SetUI(ui);
	}
	~Background()
	{
		size_t i = _ui.index();
		if (i == 1)
			delete (get<Sprite9*>(_ui));
	}
private:
	Background() :
		_extraSize{},
		_offset{}
	{}

	struct UI
	{
		std::size_t _type;
		gcSprite _spr;
		Sprite9* _spr9;
	}_ui;

	Point _extraSize;
	Point _offset;
};


}