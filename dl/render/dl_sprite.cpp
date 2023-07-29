#include "render/dl_sprite.h"
#include "io/dl_input.h"

namespace dl
{

void Sprite::Render()
{
	if (_ui && IsPickup())
	{
		//g_factory->SetOrderPickup(_z);
	}

	//g_factory->

	VK::Canvas* canvas = g_vk->GetCanvas(_id[0]);
	assert(canvas);
	const SpriteID& id = g_factory->GetImp()->_idTrans;

	if (_id[1] == -1
		|| !IsColorOne()
		|| (_id[0] >= id[0]))
	{	//可能是半透明
		canvas->_allSpriteTrans.push_back(this);
	}
	else
		canvas->_allSprite.push_back(this);
}

float Sprite::GetOrder() const
{
	return _z;
}


Quad Sprite::GetQuad() const
{
	return _quad;
}


void Sprite::SetOrder(float order)
{
	if (order < 0)
	{
		log_err("设置范围错误，必须是[0, 1)：{}", order);
		_z = 0;
	}
	else if (order >= 1.0f)
	{
		log_err("设置范围错误，必须是[0, 1)：{}", order);
		_z = 1.0f - std::numeric_limits<float>::epsilon();
	}
	else
		_z = order;
}

void Sprite::SetQuad(const Quad& quad)
{
	_quad = quad;
}


void Sprite::SetColor(const Color& c)
{
	for (auto& iter : _col)
		iter = c;
}


void Sprite::SetColor(const Color& col, size_t index)
{
	if (index >= _col.size())
	{
		log_err("越界：{}", index);
		return;
	}
	_col[index] = col;
}


void Sprite::SetUV(size_t index, const UV& uv)
{
	if (index >= _uv.size())
	{
		log_err("越界：{}", index);
		return;
	}
	_id._rect = -1;
	_uv[index] = uv;
}

UV Sprite::GetUV(size_t index)
{
	if (index >= _uv.size())
	{
		log_err("越界：{}", index);
		return {};
	}
	return _uv[index];
}


bool Sprite::IsColorOne()
{
	return _col[0][3] == 1.0f
		&& _col[1][3] == 1.0f
		&& _col[2][3] == 1.0f
		&& _col[3][3] == 1.0f;
}


bool Sprite::IsPickup()
{
	/*if (_ui && g_factory->GetOrderPickup() < _z)
	{
		return false;
	}*/
	//鼠标转换到自己坐标系
	Position pos = _coor ? _coor->WorldToThis(toPosition(g_input->GetCursorPosition())) 
		: toPosition(g_input->GetCursorPosition());
	return Math::IsDotInTriangle(pos, Align::GetQuadTriangle0(_quad))
		|| Math::IsDotInTriangle(pos, Align::GetQuadTriangle1(_quad));
}

Sprite::Sprite() :
	_coor(nullptr),
	_viewport(nullptr),
	_scissorRect(nullptr),
	_sampler(0),
	_ui(false),
	_bOwnCoor{false}
{

}

Sprite::~Sprite()
{
	if (_bOwnCoor)
		delete _coor;
}




//Sprite::Sprite(const Sprite& spr)
//{
//	//_imp = new SpriteImp(*spr._imp);
//}


//Sprite::Sprite()
//{
//	//_imp = new SpriteImp;
//}


//Sprite::~Sprite()
//{
//	//delete _imp;
//}

//-----------------------------------------SpriteSheet-----------------------------------------

SpriteSheet::SpriteSheet() : 
	_t(0),
	_fps(0),
	_coor(nullptr),
	_bOwnCoor{false}
{

}


gcSprite SpriteSheet::operator[](size_t index)
{
	if (index >= _allSprite.size())
	{
		log_err("越界：{}", index);
		return g_factory->CreateSpriteDefault();
	}

	return _allSprite[index];
}

const gcSprite SpriteSheet::Get(size_t index) const
{
	if (index >= _allSprite.size())
	{
		log_err("越界：{}", index);
		return g_factory->CreateSpriteDefault();
	}

	return _allSprite[index];
}


void SpriteSheet::PushBack(gcSprite spr)
{
	_allSprite.push_back(spr);
	if (spr->IsOwnCoor())
		spr->GetCoor()->SetParent(_coor);
	else
		spr->SetCoor(_coor);
}



void SpriteSheet::SetCoor(Coor* coor, bool own /*= false*/)
{
	_coor = coor;
	_bOwnCoor = own;
	for (gcSprite& spr : _allSprite)
	{
		if (spr->IsOwnCoor())
			spr->GetCoor()->SetParent(_coor);
		else
			spr->SetCoor(_coor);
	}
}


void SpriteSheet::SetOrder(float order)
{
	for (int i = 0; i != _allSprite.size(); ++i)
		_allSprite[i]->SetOrder(order);
}

void SpriteSheet::RenderFrame(size_t index)
{
	if (index >= _allSprite.size())
	{
		log_err("越界：{}", index);
		return;
	}

	_allSprite[index]->Render();
}


void SpriteSheet::Render(Float dt)
{
	if (_fps)
	{
		_t += dt;
		unsigned frm = unsigned(_t * _fps);
		if (frm >= _allSprite.size() * 10)
		{
			_t = 0;
			RenderFrame(0);
		}
		else
			RenderFrame(size_t(frm % _allSprite.size()));
	}
	else
		RenderFrame(0);
}


SpriteSheet::~SpriteSheet()
{
	if(_bOwnCoor)
		delete _coor;
}

}