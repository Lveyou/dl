/**
* @file		dl_ui_panel.h
* @brief	ui之panel
*
*
* @version	1.0
* @author	lveyou
* @date		23-08-31
* 
* @note		表示多个元素组合成的界面
*			接口命名：代理子元素函数，使用Element开头
*			获取控件：Ex开头
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include "misc/dl_component_use.h"
#include "base/dl_type_def.h"
#include "misc/dl_locator.h"
#include "base/dl_tree.h"
#include "dl_ui_background.h"
#include "render/dl_factory.h"
#include "ui/dl_ui_sprite.h"
#include "ui/dl_ui_text.h"
#include "ui/dl_ui_msg_box.h"
#include "ui/dl_ui_button_sprite.h"
#include "ui/dl_ui_button_sprite9.h"
#include "io/dl_json.h"

namespace dl::UI
{
enum class ElementType
{
	UNKNOWN = -1,
	BACKGROUND,
	TEXT,
	BUTTON,
	MSG_BOX,
	LOCATOR,
	LIST_BOX,
};

inline ElementType String2ElementType(std::string_view str)
{
	if (String::EqualToLower(str, "text"))
		return ElementType::TEXT;
	if (String::EqualToLower(str, "msg_box"))
		return ElementType::MSG_BOX;
	if (String::EqualToLower(str, "button"))
		return ElementType::BUTTON;
	if (String::EqualToLower(str, "background"))
		return ElementType::BACKGROUND;
	if (String::EqualToLower(str, "locator"))
		return ElementType::LOCATOR;
	if (String::EqualToLower(str, "list_box"))
		return ElementType::LIST_BOX;

	log_err("未知的type字段：{}", str);
	return ElementType::UNKNOWN;
}

class EditBox;

//! UI面板
class Panel
{
	friend class Manager;
public:
	enum PickupMode
	{
		E_SIZE = 1 << 0,	//!< 自己大小
		E_ELEMENT = 1 << 1,	//!< 子元素
		E_CHILD = 1 << 2,	//!< 子面板
	};
	enum OrderMode
	{
		AUTO,		//!< 自动设置
		CUSTOM,		//!< 手动设置
		FORCE,		//!< 强行设置全局
	};
	/**
	* @brief 添加一个Element
	*/
	void AddCpt(Components* cpt);
	/**
	* @brief 添加一个Element
	*/
	template<typename T>
	void Add(T* p)
	{
		AddCpt(p->GetCpt());
	}
	//! 脚本导出使用
	void Add(Text* p) { AddCpt(p->GetCpt()); }
	/**
	* @brief 添加多个Element，通过json文件
	*/
	void Add(std::string_view json_path);
	/**
	* @brief 添加子panel
	*/
	void AddPanel(Panel* child);

	/**
	* @brief 移除子Element，不删除
	* @note 仅移除，不会重新刷其他内容的位置
	*/
	void DelCpt(Components* cpt);
	/**
	* @brief 添加一个Element
	*/
	template<typename T>
	void Del(T* p)
	{
		DelCpt(p->GetCpt());
	}
	/**
	* @brief 克隆
	*/
	Panel* Clone();

	/**
	* @brief 设置 像素位置
	*/
	void SetPosPixel(const Position& pos_pixel)
	{
		if (!_bAutoCoor)
		{
			log_err0("关闭了自动设置位置，设置像素位置无效！");
			return;
		}
		_posPixel = pos_pixel;
		_coor->SetPosition(_posPixel - Align::Size2Anchor(GetSize(), _align));
	}
	void DtPosPixel(const Position& dt)
	{
		if (!_bAutoCoor)
		{
			log_err0("关闭了自动设置位置，设置像素位置无效！");
			return;
		}
		_posPixel += dt;
		_coor->DtPosition(dt);
	}
	/**
	* @brief 设置 比例位置
	*/
	void SetPosScale(const Position& pos_scale)
	{
		if (!_bAutoCoor)
		{
			log_err0("关闭了自动设置位置，设置比例位置无效！");
			return;
		}
		_posScale = pos_scale;
		_bNeedRefreshPos = true;
	}
	/**
	* @brief 设置 在父节点的对齐
	*/
	void SetAlign(const Align::Direction2& hv)
	{
		_align = hv;
		_bNeedRefreshPos = true;
	}
	/**
	* @brief 设置Locator
	* @note Locator只影响元素，不影响子panel
	*/
	void SetLocator(const Locator& loc)
	{
		_locator = loc;
		_bNeedRefreshLocator = true;
	}
	void SetLocator(const Locator::SL& sl)
	{
		SetLocator(Locator{ sl });
	}
	void SetLocator(std::string_view name);
	/**
	* @brief 设置是否自动调整位置
	* @note 关闭后获得Coor控制权
	*/
	void SetAutoCoor(bool auto_coor) { _bAutoCoor = auto_coor; }
	/**
	* @brief 设置是否自动执行
	* @note 自动执行的前提是 父节点开启自动执行
	*/
	void SetAutoRun(bool auto_run) { _bAutoRun = auto_run; }
	/**
	* @brief 设置是否自动绘制
	* @note 默认开启，表示调用Update则自动调用Render
	*/
	void SetAutoRender(bool auto_render) { _bAutoRender = auto_render; }
	/**
	* @brief 设置order模式
	* @note 
	*/
	void SetOrderMode(OrderMode mode)
	{
		_orderMode = mode;
		_refresh_order();
	}
	/**
	* @brief 设置order
	* @note OrderMode::FORCE 才能设置
	*/
	void SetOrder(float order)
	{
		assert(_orderMode == OrderMode::FORCE);
		if (_orderMode == OrderMode::FORCE)
		{
			_order = order;
			_refresh_order();
		}
	}
	/**
	* @brief 设置order
	* @note OrderMode::CUSTOM 才能设置
	*/
	void SetOrderInParent(int order_parent)
	{
		assert(_orderMode == OrderMode::CUSTOM);
		if (_orderMode == OrderMode::CUSTOM)
		{
			_orderInParent = order_parent;
			_refresh_order();
		}
	}
	void RefreshOrder()
	{
		_refresh_order();
	}
	/**
	* @brief 设置名字
	*/
	void SetName(std::string_view name)
	{
		_name = name;
	}

	/**
	* @brief 设置被选中的元素
	*/
	void SetSelect(size_t index)
	{
		size_t i = 0;
		for (auto& iter : _allEle)
		{
			if (auto comp = iter->Get<Cpt::SetSelect>())
			{
				comp->Call(i == index);
			}
			++i;
		}
	}
	/**
	* @brief 设置元素是否选中
	*/
	void ElementSetSelect(size_t index, bool select)
	{
		if (index >= _allEle.size())
			log_err0("越界！");
		if (auto comp = _allEle[index]->Get<Cpt::SetSelect>())
		{
			comp->Call(select);
			return;
		}
		log_err0("对象没有SetSelect组件！");
	}
	/**
	* @brief 设置所有子元素的选中状态
	*/
	void SetSelectAll(bool select)
	{
		for (auto& iter : _allEle)
		{
			if (auto comp = iter->Get<Cpt::SetSelect>())
			{
				comp->Call(select);
			}
		}
	}
	/**
	* @brief 执行逻辑
	* @node 默认情况会自动调用
	*/
	void Update();
	/**
	* @brief 执行绘制
	* @node 默认情况会自动调用
	* @note 如果关闭了自动执行，但手动调用了Update，则也自动调用Render，
	*		可通过SetAutoRender关闭
	*/
	void Render();
	/**
	* @brief 执行逻辑Radio
	* @node 手动调用，把子panel作为radio处理
	*/
	void UpdateRadio();
	/**
	* @brief 执行了Update
	*/
	bool IsUpdate() { return _bUpdate; }
	/**
	* @brief 执行了Render
	*/
	bool IsRender() { return _bRender; }
	/**
	* @brief 返回名字
	*/
	std::string GetName() const { return _name; }
	/**
	* @brief 返回坐标系
	* @note 通过SetAutoCoor取消自动定位
	*/
	Coor* GetCoor()
	{
		assert(!_bAutoCoor);
		return _coor;
	}
	Coor* GetCoorRef()
	{
		return _coor;
	}
	/**
	* @brief 返回父panel
	*/
	Panel* GetParent()
	{
		if(_node->GetParent())
			return _node->GetParent()->GetValue();
		return nullptr;
	}
	/**
	* @brief 返回子panel
	*/
	std::vector<Panel*> GetChildAll()
	{
		std::vector<Panel*> ret;
		for (auto& iter : _node->GetChild())
			ret.push_back(iter->GetValue());
		return ret;
	}
	/**
	* @brief 返回子panel数量
	*/
	size_t GetChildNum(bool recursion = false)
	{
		size_t ret = _node->GetChild().size();
		if (recursion)
		{
			for (auto& iter : _node->GetChild())
				ret += iter->GetValue()->GetChildNum(true);
		}
		return ret;
	}
	/**
	* @brief 返回子panel下标
	*/
	size_t GetChildIndex(Panel* child)
	{
		size_t i = 0;
		for (auto& iter : _node->GetChild())
		{
			if (iter->GetValue() == child)
				return i;
			++i;
		}
		return -1;
	}
	
	/**
	* @brief 返回子panel
	*/
	Panel* GetChild(size_t i)
	{
		auto& vec = _node->GetChild();
		if (i >= vec.size())
		{
			log_err("下标越界！");
			return nullptr;
		}
		return vec[i]->GetValue();
	}
	/**
	* @brief 返回被选中的子panel
	*/
	Panel* GetChildSelect();
	/**
	* @brief 设置被选中的子panel，可以传空
	*/
	void SetChildSelect(Panel* panel);
	/**
	* @brief 返回光标悬停的子panel
	*/
	Panel* GetChildPickup();

	//! 返回第一个满足条件的组件下标
	template<typename T>
	std::size_t GetIndex()
	{
		size_t i = 0;
		for (auto& iter : _allEle)
		{
			if (auto comp = iter->Get<T>())
			{
				if (comp->Call())
					return i;
			}
			++i;
		}
		return -1;
	}
	//! 返回第一个满足条件的组件
	template<typename T>
	Components* Get()
	{
		for (auto& iter : _allEle)
		{
			if (auto comp = iter->Get<T>())
			{
				if (comp->Call())
					return iter;
			}
		}
		return nullptr;
	}

	/**
	* @brief 返回被点击的元素
	* @retval 没有返回-1
	*/
	size_t GetClickIndex()
	{
		return GetIndex<Cpt::IsClick>();
	}
	/**
	* @brief 返回被按下的元素
	* @retval 没有返回-1
	*/
	size_t GetDownIndex()
	{
		return GetIndex<Cpt::IsDown>();
	}

	/**
	* @brief 返回被选中的元素下标
	* @retval 没有返回-1
	*/
	size_t GetSelectIndex()
	{
		return GetIndex<Cpt::IsSelect>();
	}

	/**
	* @brief 返回被选中的元素
	* @retval 没有返回空指针
	*/
	Components* GetSelect()
	{
		return Get<Cpt::IsSelect>();
	}

	std::string GetSelectName()
	{
		Components* cpt = GetSelect();
		return cpt ? cpt->GetName() : "";
	}

	/**
	* @brief index元素是否选中状态
	* @retval 失败返回false，并输出日志
	*/
	bool IsSelectIndex(size_t index)
	{
		if (index >= _allEle.size())
		{
			log_err0("越界！");
			return false;
		}
		if (auto comp = _allEle[index]->Get<Cpt::IsSelect>())
		{
			return comp->Call();
		}

		log_err0("对象没有Open组件！");
		return false;
	}

	/**
	* @brief 返回大小
	*/
	Position GetSize()
	{
		if (_bSizeAuto)
			return _locator.GetSize();
		return _size;
	}
	/**
	* @brief 返回所有元素和子节点组成的包围盒
	*/
	RectF GetRect();

	Position GetPosition()
	{
		return _coor->GetPosition();
	}

	const Locator& GetLocator()
	{
		return _locator;
	}
	/**
	* @brief 返回第n个元素
	* @param 注意按钮均为Button
	*/
	template<typename T>
	T* GetElement(size_t n = 0)
	{
		if(n == 0)
			return Cpt::GetFirst<T>(_allEle);
		else
			return Cpt::GetN<T>(_allEle, n);
	}

	//! 返回所有类型的元素
	template<typename T>
	std::vector<T*> GetElementVector()
	{
		std::vector<T*> ret;
		for (auto& iter : _allEle)
		{
			T* cpt = iter->Cast<T>();
			if (cpt)
				ret.push_back(cpt);
		}
		return ret;
	}

	//! 是否被鼠标选中（任意子元素、子面板被选中）
	bool IsPickup()
	{
		if (_pickupMode & E_SIZE)
		{
			if (g_factory->GetOrderPickup() < _order)
				return false;
			Position pos = _coor->WorldToThis(toPosition(g_input->GetCursorPosition()));
			Position size = toPosition(GetSize());
			if (pos[0] >= 0
				&& pos[1] >= 0
				&& pos[0] <= size[0]
				&& pos[1] <= size[1])
				return true;
		}
		if (_pickupMode & E_ELEMENT)
		{
			for (Components* cpt : _allEle)
			{
				Cpt::IsPickup* comp = cpt->Get<Cpt::IsPickup>();
				if (!comp)
					continue;
				if (comp->Call())
					return true;
			}
		}
		if (_pickupMode & E_CHILD)
		{
			for (auto& iter : _node->GetChild())
			{
				Panel* child = iter->GetValue();
				if (child->IsPickup())
					return true;
			}
		}
		return false;
	}

	// 指定大小
	void SetSize(const Position& size)
	{
		_size = size;
		_bSizeAuto = false;
		_bSizeFull = false;
		_refresh_size();
	}
	// 设置拾取模式
	void SetPickupMode(PickupMode mode)
	{
		_pickupMode = mode;
	}
	// 与父节点一样大
	void SetSizeFull()
	{
		_bSizeFull = true;
		_refresh_size();
	}

	void OnChangeElementData(Components* cpt);

	bool IsAutoRun() { return _bAutoRun; }
	//----------------------------------辅助函数-----------------------------
	//! 返回第n个按钮
	UI::Button* ExGetButton(size_t n = 0, bool show_log = true);
	UI::ButtonSprite* ExGetButtonSprite(size_t n = 0, bool show_log = true);
	UI::ButtonSprite9* ExGetButtonSprite9(size_t n = 0, bool show_log = true);
	//! 返回第n个列表框
	UI::EditBox* ExGetEditBox(size_t n = 0, bool show_log = true);
	//! 返回第n个text
	UI::Text* ExGetText(size_t n = 0, bool show_log = true);
	//! 设置第n个text内容
	void ExSetString(std::string_view str, size_t n = 0);

	void SetDebugName(std::string_view name)
	{
#ifndef NDEBUG
		_debugName = name;
#endif
	}
private:
	Panel() :
		_order{ Z_DEFAULT_PANEL },
		_orderMode{ OrderMode::AUTO },
		_orderInParent{ -1 },
		_bAutoRun{ true },
		_bAutoRender{ true },
		_bNeedRefreshPos{ false },
		_bNeedRefreshLocator{ false },
		_bDisableLocator{ false },
		_bAutoCoor{ true },
		_bUpdate{ false },
		_bRender{ false },
		_pickupMode{ E_SIZE },
		_align{ Align::LT },
		_posPixel{},
		_posScale{},
		_size{},
		_bSizeFull{ true },
		_bSizeAuto{ false }
	{
		_coor = Coor::Create();
	}
	~Panel()
	{
		//删除元素
		for (Components*& cpt : _allEle)
		{
			if (cpt->IsPure())
				delete cpt;
			else if (auto comp = cpt->Get<Cpt::DeleteThis>())
			{
				comp->Call();
			}

		}
		delete _coor;
	}
#ifndef NDEBUG
	std::string _debugName;
#endif

	// 添加到 Scene时自动设置
	std::string _name;
	std::vector<Components*> _allEle;// 子元素

	Coor* _coor;
	// 全局偏移（受 order模式控制）
	float _order;
	OrderMode _orderMode;
	int _orderInParent; 

	bool _bAutoRun;// 自动运行（由父节点调用Update和Render）
	bool _bAutoRender;// 如果调用了Update，则自动调用Render（由父节点）
	bool _bNeedRefreshPos; // 更新位置
	bool _bNeedRefreshLocator; // 重新定位
	bool _bDisableLocator;// 禁用定位器，暂未使用
	bool _bAutoCoor;// 接手Coor后，需要设为真
	bool _bUpdate;// 此帧是否已运行
	bool _bRender;// 此帧是否已绘制
	PickupMode _pickupMode;

	//树节点引用
	NTree<Panel*>::Node* _node;

	//location
	Align::Direction2 _align; // 在父节点的对齐
	Position _posPixel;
	Position _posScale;

	//locator
	Locator _locator;

	Position _size;		// 指定大小
	bool _bSizeFull;// 与父节点同大小
	bool _bSizeAuto; // 自动大小

	void _refresh_lang()
	{

	}

	//! 更据父节点大小更新自己位置，并调用子元素更新
	void _refresh_pos(const Position& size);

	//! 更新大小
	void _refresh_size();
	//! 更新order
	void _refresh_order();

	void _update_child();
	void _render_child();

	void _update_cpt_drag(Components* cpt);
	void _update_cpt_radio(Components* cpt);
};

}

#endif