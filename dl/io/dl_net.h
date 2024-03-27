/**
* @file		dl_net.h
* @brief	网络系统
*
*
* @version	1.0
* @author	lveyou
* @date		23-10-30
*
* @note		基于asio
*/
#pragma once

#include <asio.hpp>

#include "io/dl_log.h"
#include "base/dl_string.h"

namespace dl
{
class Network
{
public:
	Network()
	{
		Debug();
	}
	/**
	* @brief 返回主机名
	*/
	static std::string GetHostName()
	{
		return asio::ip::host_name();
	}
	/**
	* @brief 返回本机ip
	*/
	//static std::string GetIpAddress()
	//{
	//	asio::io_context io;
	//	asio::ip::udp::resolver r{ io };
	//	asio::query q{ udp::v4(), "google.com", "" };

	//}
	/**
	* @brief 返回本地ip
	*/
	static std::vector<std::string> GetIpAddressLocal(bool ipv4 = true)
	{
		using namespace asio;

		std::vector<std::string> ret;

		io_service io_service;
		ip::tcp::resolver resolver(io_service);
		ip::tcp::resolver::query query(ip::host_name(), "");
		ip::tcp::resolver::iterator endpoint_iterator = resolver.resolve(query);
		ip::tcp::resolver::iterator end;

		for (; endpoint_iterator != end; ++endpoint_iterator) 
		{
			ip::basic_endpoint<ip::tcp> ep = endpoint_iterator->endpoint();
			if (!ep.address().is_loopback() 
				&& ep.address().is_v4() == ipv4) 
			{
				ret.push_back(ep.address().to_string());
			}
		}
		return ret;
	}
	/**
	* @brief 返回第一个本地ip，失败返回127.0.0.1
	*/
	static std::string GetIpAddressLocalFirst(bool ipv4 = true)
	{
		using namespace asio;
		return {};
	}
	/**
	* @brief 返回外网ip
	* @todo 需通过http请求获取
	*/
	static std::string GetIpAddressExternal(std::string_view url, bool ipv4 = true)
	{
		return {};
		//using namespace asio;

		//// 创建IO服务对象
		//io_service service;

		//// 创建解析器对象
		//ip::udp::resolver resolver(service);

		//// 查询"myip.com"或其他提供外网IP信息的网站
		//ip::udp::resolver::query query(url.data(), "");
		//ip::udp::resolver::iterator endpoint_iterator = resolver.resolve(query);
		//ip::udp::resolver::iterator end;

		//// 发起连接并获取外网IP地址
		//error_code error;
		//ip::udp::socket socket(service);
		//connect(socket, endpoint_iterator, error);
		//if (error) 
		//{
		//	log_err("获取外网IP失败: {}", CodeCvt::MultiByteToUtf8(error.message()));
		//	return {};
		//}
		//ip::udp::endpoint endpoint = socket.local_endpoint();
		//return endpoint.address().to_string();
	}

	void Debug()
	{
		log_msg("----------------网络信息-------------\n"
			"主机名：{}\n"
			"本地ip：{}\n"
			"外网ip：{}\n",
			GetHostName(),
			String::Splicing(GetIpAddressLocal()),
			GetIpAddressExternal("baidu.com"));
	}
};

extern Network* g_net;
}