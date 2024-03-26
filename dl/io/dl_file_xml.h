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
		if (_doc.LoadFile(path_name) != XML_SUCCESS)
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
	* @retval 失败返回空指针，并输出日志
	*/
	XMLElement* GetChildElement(XMLElement* ele, const std::vector<std::string_view>& vec_name)
	{
		if (vec_name.empty())
		{
			log_err("vec_name为空！");
			return nullptr;
		}
		if (!ele)
		{
			log_err("ele为空！");
			return nullptr;
		}
		std::string str;
		for (std::string_view& name : vec_name)
		{
			str += "->";
			str += name;
			ele = ele->FirstChildElement(name);
			if (!ele)
			{
				log_err("子元素获取失败：{}", str);
				return nullptr;
			}
		}
		return ele;
	}
	/**
	* @brief 获取子元素
	* @param[in] vec_name 子元素路径
	* @retval 失败返回空指针，并输出日志
	*/
	XMLElement* GetChildElement(const std::vector<std::string_view>& vec_name)
	{
		XMLElement* ele = _doc.RootElement();
		return GetChildElement(ele, vec_name);
	}
private:
	XMLDocument _doc;
};


}