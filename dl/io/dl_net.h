/**
* @file		dl_net.h
* @brief	网络系统
*
*
* @version	1.0
* @author	lveyou
* @date		23-10-30
*
* @note		基于asio，TCP为 Client/Server类，UDP为 ClientUdp/ServerUdp类
*/
#pragma once

#include "io/dl_log.h"
#include "base/dl_string.h"
#include "system/dl_thread.h"

#ifndef NDEBUG
#define DL_NETWORK_DEBUG_INFO
#endif

namespace dl
{
	constexpr uint32_t NETWORK_MESSAGE_TAG = 0x1efe9722;
//! 网络消息头
struct MsgHead
{
	uint32_t _magic;
	uint32_t _size;
	uint32_t _check;
	bool _compress;
};
//! upd消息
struct UdpMessage
{
	std::string _ip;
	uint16_t _port;
	Buffer _buf;
};
//! 多线程队列
template<typename T>
struct ListMultiThread
{
	std::mutex _mutex;// 队列锁
	std::list<T> _list;// 先入先出队列
	std::list<T> _listTemp;// 主线程缓冲

	T* Beg()
	{
		_mutex.lock();
		if (_list.empty())
		{
			_mutex.unlock();
			return nullptr;
		}
		return &_list.front();
	}
	void End()
	{
		_list.pop_front();
		_mutex.unlock();
	}

	// todo 左值引用
	void Add(const T& buf)
	{
		if (_mutex.try_lock())
		{
			_list.splice(_list.begin(), _listTemp);
			_list.push_back(buf);
			_mutex.unlock();
			return;
		}
		_listTemp.push_back(buf);
	}
};
using BufferList = ListMultiThread<Buffer>;
using UdpMessageList = ListMultiThread<UdpMessage>;

class ClientImp;
//! TCP客户端
class Client
{
public:
	bool Connent(std::string_view ip, uint16_t port);
	void Send(BufferView buf);

	Client();
	~Client();
private:
	ClientImp* _imp;
	Thread* _t;
	std::atomic_bool _bEnd;
	BufferList _bufList;

	static void _thread_run(void*);// 主循环
};


class ServerImp;
//! TCP服务器
class Server
{
public:
	bool Accept(uint16_t port);
	void Run();

	std::string GetIp();
	uint16_t GetPort();

	Server();
	~Server();
private:
	ServerImp* _imp;
	Thread* _t;

	static void _thread_run(void*);
};

class ClientUdpImp;
//! UDP客户端
class ClientUdp
{
public:
	void SetAddress(std::string_view ip, uint16_t port, bool broadcast = false);
	void Send(BufferView buf);
	void Send(std::string_view str)
	{
		Send(CreateBufferView(str));
	}
	Buffer* GetPopMsg() { return _bufListRecv.Beg(); }
	void PopMsg() { _bufListRecv.End(); }

	ClientUdp();
	~ClientUdp();
private:
	ClientUdpImp* _imp;
	std::atomic_bool _bEnd;
	Thread* _tSend;
	Thread* _tRecv;
	BufferList _bufListSend;
	BufferList _bufListRecv;

	static void _thread_send(void*);
	static void _thread_recv(void*);
};

class ServerUdpImp;
//! UDP服务器
class ServerUdp
{
	friend class ServerUdpImp;
public:
	void Start(std::string_view ip, uint16_t port);

	UdpMessage* GetPopMsg() { return _listMsg.Beg(); }
	void PopMsg() { _listMsg.End(); }

	std::string GetIp();
	uint16_t GetPort();

	ServerUdp();
	~ServerUdp();
private:
	ServerUdpImp* _imp;
	Thread* _t; 
	UdpMessageList _listMsg;

	static void _thread_run(void*);
};
//! 网络框架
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