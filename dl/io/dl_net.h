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

#include "io/dl_log.h"
#include "base/dl_string.h"
#include "system/dl_thread.h"


namespace dl
{
	constexpr uint32_t NETWORK_MESSAGE_TAG = 0x1efe9722;

	struct MsgHead
	{
		uint32_t _magic;
		uint32_t _size;
		uint32_t _check;
		bool _compress;
	};

class ClientImp;
class Client
{
public:
	bool Connent();
	void Send(BufferView buf);

	Client();
	~Client();
private:
	ClientImp* _imp;
	Thread* _t;
	std::atomic_bool _bEnd;

	std::mutex _mutexSend;// send队列锁
	std::list<Buffer> _listSend;// send队列
	std::list<Buffer> _listSendTemp;// 主线程send缓冲
	static void _thread_run(void*);// 主循环
};


class ServerImp;
class Server
{
public:
	bool Accept();
	void Run();

	Server();
	~Server();
private:
	ServerImp* _imp;
	Thread* _t;

	static void _thread_run(void*);
};

class ClientUdpImp;
class ClientUdp
{
public:
	void SetAddress(std::string_view ip, uint16_t port);
	void Send(BufferView buf);

	ClientUdp();
	~ClientUdp();
private:
	ClientUdpImp* _imp; 
	Thread* _t;
	std::atomic_bool _bEnd;

	std::mutex _mutexSend;// send队列锁
	std::list<Buffer> _listSend;// send队列
	std::list<Buffer> _listSendTemp;// 主线程send缓冲
	static void _thread_run(void*);// 主循环
};

class ServerUdpImp;
class ServerUdp
{
public:
	void Run();

	ServerUdp();
	~ServerUdp();
private:
	ServerUdpImp* _imp;
	Thread* _t;

	static void _thread_run(void*);
};

class Network
{
public:
	Network()
	{
		//Debug();
	}
	/**
	* @brief 返回主机名
	*/
	static std::string GetHostName();

	/**
	* @brief 返回本地ip
	*/
	static std::vector<std::string> GetIpAddressLocal(bool ipv4 = true);
	/**
	* @brief 返回第一个本地ip，失败返回127.0.0.1
	*/
	static std::string GetIpAddressLocalFirst(bool ipv4 = true)
	{
		std::vector<std::string> vec = GetIpAddressLocal(ipv4);
		return vec.empty() ? "127.0.0.1" : vec[0];
	}

	void Debug()
	{
		log_msg("----------------网络信息-------------\n"
			"主机名：{}\n"
			"本地ip：{}\n",
			GetHostName(),
			String::Splicing(GetIpAddressLocal()));
	}
};

extern Network* g_net;
}