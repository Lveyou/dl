/**
* @file		dl_tree.ixx
* @brief	N叉树
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-05
*
* @note		为什么C++没有N叉树？
* @note		空树不存在根节点
* @note		如果T为指针，并不释放内存（和标准库一致）
*/
#pragma once

#include <vector>
#include <list>

#include "io/dl_log.h"

namespace dl
{

template<typename T>
class NTree
{
public:
	struct Node
	{
		T _v;
		Node* _parent;
		std::vector<Node*> _child;
		Node(const T& v, Node* parent) :
			_parent{ parent },
			_v{v}
		{}

		T& GetValue() { return _v; }
		Node* GetParent() { return _parent; }
		std::vector<Node*>& GetChild() { return _child; }
		/*T& operator->()
		{
			return _v;
		}
		T& operator*()
		{
			return _v;
		}*/
	};

	NTree()
	{}
	
	/**
	* @brief 添加，parent为nullptr时，为添加根节点
	* @retval 返回节点，失败返回空指针
	*/
	Node* Add(const T& v, const T& parent)
	{
		if (!parent)
		{
			if (!_allNode.empty())
			{
				log_err0("根节点已经存在，不能重复添加！");
				return nullptr;
			}
			Node* node = new Node(v, nullptr);
			_allNode.push_back(node);
			return node;
		}

		Node* node_parent = Get(parent);
		if (!node_parent)
		{
			log_err0("父节点不存在！");
			return nullptr;
		}
		Node* node = new Node(v, node_parent);
		_allNode.push_back(node);
		node_parent->_child.push_back(node);
		return node;
	}
	/**
	* @brief 查找，失败返回nullptr
	*/
	Node* Get(T v)
	{
		for (Node* node : _allNode)
		{
			if (v == node->_v)
				return node;
		}
		return nullptr;
	}
	/**
	* @brief 修改父节点
	*/
	void SetParent(Node* node, Node* parent)
	{
		if (!parent)
		{
			log_err0("parent不能为空！");
			return;
		}
		if (!node->_parent)
		{
			log_err0("自己不能为空节点！");
			return;
		}

		auto iter = std::find(_allNode.begin(), _allNode.end(), node);
		if (iter == _allNode.end())
		{
			log_err0("节点不存在！");
			return;
		}
		auto iter_parent = std::find(_allNode.begin(), _allNode.end(), parent);
		if (iter_parent == _allNode.end())
		{
			log_err0("parent节点不存在！");
			return;
		}
		auto iter_child = std::find(node->_parent->_child.begin(), node->_parent->_child.end(), node);
		if (iter_child == node->_parent->_child.end())
		{
			log_err0("旧parent不包含自身！");
			return;
		}
		node->_parent->_child.erase(iter_child);
		parent->_child.push_back(node);
		node->_parent = parent;
	}
	/**
	* @brief 遍历，保证父节点先遍历
	*/
	template<typename F>
	void ForEach(F func)
	{
		if (_allNode.empty())
			return;

		std::stack<Node*> s;
		s.push(_allNode.front());

		while (!s.empty())
		{
			Node* node_this = s.top();
			s.pop();
			func(node_this->_v);

			//反向遍历
			auto& c = node_this->_child;
			for (auto iter = c.rbegin(); iter != c.rend(); ++iter)
			{
				Node* node = *iter;
				s.push(node);
			}
		}
	}

	//! 标准库迭代方法不保证父节点先遍历
	auto begin() { return _allNode.begin(); }
	auto end() { return _allNode.end(); }

	~NTree()
	{
		for (Node* node : _allNode)
		{
			delete node;
		}
	}
private:
	std::list<Node*> _allNode;//所有节点，第一个为根节点
};

}