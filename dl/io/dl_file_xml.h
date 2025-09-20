/**
* @file		dl_file_xml.h
* @brief	xml文件操作相关
*
*
* @version	1.0
* @author	lveyou
* @date		24-03-26
*
* @note		基于tinyxml2，直接暴露接口，只做简单封装
*/
#pragma once
#include <tinyxml2.h>

namespace dl
{
using namespace tinyxml2;

// 元素封装
class FileXmlElement
{
public:
	/**
	* @brief 设置属性
	* @param[in] name 属性名
	* @param[in] value 值
	* @retval 失败输出日志
	*/
	template<IsBase T>
	void SetAttribute(std::string_view name, T value)
	{
		if (_invalid())
			return;
		_ele->SetAttribute(name.data(), value);
	}
	void SetAttribute(std::string_view name, std::string_view value)
	{
		if (_invalid())
			return;
		_ele->SetAttribute(name.data(), value.data());
	}
	void SetAttribute(std::string_view name, const std::string& value)
	{
		if (_invalid())
			return;
		_ele->SetAttribute(name.data(), value.c_str());
	}
	/**
	* @brief 获取子元素
	* @param[in] vec_name 子元素路径
	* @retval 失败返回空
	*/
	FileXmlElement GetChildElement(const std::vector<std::string_view>& vec_name)
	{
		FileXmlElement ret;
		if (vec_name.empty())
		{
			log_err("vec_name为空！");
			return ret;
		}

		if (_invalid())
			return ret;

		ret._ele = _ele;
		std::string str = ret._ele->Name();
		for (const std::string_view& name : vec_name)
		{
			str += "->";
			str += name;
			ret._ele = ret._ele->FirstChildElement(name.data());
			if (!ret._ele)
			{
				log_err("子元素获取失败：{}", str);
				return ret;
			}
		}
		return ret;
	}
	void Set(XMLElement* ele) { _ele = ele; }
	XMLElement* Get() { return _ele; }


	FileXmlElement() :
		_ele{ nullptr }
	{}
private:
	XMLElement* _ele;
	bool _invalid()
	{
		if (!_ele)
		{
			log_err("ele无效！");
			return true;
		}
		return false;
	}
};
//! xml文件处理
class FileXml
{
public:
	/**
	* @brief 打开xml文件
	* @param[in] path_name 路径名称
	* @retval 如果失败，会输出日志
	*/
	bool Open(std::string_view path_name)
	{
		if (_doc.LoadFile(path_name.data()) != XML_SUCCESS)
		{
			log_err("xml文件打开失败：{}", path_name);
			return false;
		}
		return true;
	}
	/**
	* @brief 保存到文件
	* @param[in] path_name 路径名称
	* @retval 如果失败，会输出日志
	*/
	bool Save(std::string_view path_name)
	{
		if (_doc.SaveFile(path_name.data()) != XML_SUCCESS)
		{
			log_err("xml文件保存失败：{}", path_name);
			return false;
		}
		return true;
	}

	/**
	* @brief 获取子元素
	* @param[in] vec_name 子元素路径
	* @retval 失败返回空
	*/
	FileXmlElement GetChildElement(const std::vector<std::string_view>& vec_name)
	{
		FileXmlElement ret;
		if (vec_name.empty())
		{
			log_err("vec_name为空！");
			return ret;
		}
		XMLElement* ele = _doc.FirstChildElement(vec_name[0].data());
		if (vec_name.size() == 1)
		{
			ret.Set(ele);
			return ret;
		}
		ret.Set(_get_child_element(ele, vec_name));
		return ret;
	}
private:
	tinyxml2::XMLDocument _doc;

	XMLElement* _get_child_element(XMLElement* ele, const std::vector<std::string_view>& vec_name)
	{
		if (!ele)
		{
			log_err("ele为空！");
			return nullptr;
		}
		std::string str{ vec_name[0] };
		for (size_t i = 1; i < vec_name.size(); ++i)
		{
			str += "->";
			str += vec_name[i];
			ele = ele->FirstChildElement(vec_name[i].data());
			if (!ele)
			{
				log_err("子元素获取失败：{}", str);
				return nullptr;
			}
		}
		return ele;
	}
};


}