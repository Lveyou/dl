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
#include "base/dl_list_mt.h"

#ifndef NDEBUG
#define DL_NETWORK_DEBUG_INFO
#endif

namespace dl
{

constexpr uint8_t NETWORK_MESSAGE_TAG = 0x1e;

struct MessageType
{

};

//! 网络消息头
struct MsgHead
{
	uint32_t _id;		//!< 协议号
	uint32_t _size;		//!< 数据大小
	uint32_t _check;	//!< 校验
	uint8_t _compress;	//!< 压缩标记
	uint8_t _magic;		//!< 魔法数字
	uint8_t _pad;
};
//! upd消息
struct UdpMessage
{
	std::string _ip;
	uint16_t _port;
	Buffer _buf;
};
//! tcp消息
struct TcpMessage
{
	MsgHead _head;
	Buffer _buf;
};

struct TcpMessageServer
{
	MsgHead _head;
	Buffer _buf;
	int _socketId;
};

using BufferList = ListMultiThread<Buffer>;
using UdpMessageList = ListMultiThread<UdpMessage>;
using TcpMessageList = ListMultiThread<TcpMessage>;

class ClientImp;
//! TCP客户端
class Client
{
public:
	bool Connent(std::string_view ip, uint16_t port);
	void Send(uint32_t msg_id, BufferView buf);
	void Send(uint32_t msg_id, const Buffer& buf)
	{
		Send(msg_id, CreateBufferView(buf));
	}
	/*template<typename T>
	void Send(const T& a)
	{
		Send(typeid(T).hash_code(), a.ToBuffer());
	}*/
	template<IsEnum E, IsPod T>
	void Send(E msg_id, const T& a)
	{
		Send((uint32_t)msg_id, CreateBufferView(a));
	}

	TcpMessage* GetPopMsg() 
	{ 
		if (_bufListRecv.PopFront(_msgTemp))
			return &_msgTemp;
		else
			return nullptr;
	}

	Client();
	~Client();
private:
	ClientImp* _imp;
	Thread* _tSend;
	Thread* _tRecv;
	std::atomic_bool _bEnd;
	TcpMessageList _bufListSend;
	TcpMessageList _bufListRecv;
	TcpMessage _msgTemp;

	static void _thread_send(void*);// 发送线程
	static void _thread_recv(void*);// 接收线程
};

class ServerImp;
//! TCP服务器
class Server
{
public:
	bool Accept(uint16_t port);
	void Run();


	template<IsEnum E, IsPod T>
	void Send(int sokect_id, E msg_id, const T& a)
	{
		_send_imp(sokect_id, (uint32_t)msg_id, CreateBufferView(a));
	}

	template<IsEnum E, IsNotPod T>
	void Send(int sokect_id, E msg_id, const T& a)
	{
		Buffer buf = a.ToBuffer();
		_send_imp(sokect_id, (uint32_t)msg_id, buf);
	}

	std::string GetIp();
	uint16_t GetPort();

	TcpMessageServer* GetPopMsg();
	void PopMsg();

	Server();
	~Server();
private:
	ServerImp* _imp;
	Thread* _t;

	static void _thread_run(void*);


	void _send_imp(int sokect_id, uint32_t msg_id, BufferView buf);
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

	Buffer* GetPopMsg()
	{
		if (_bufListRecv.PopFront(_bufTemp))
			return &_bufTemp;
		else
			return nullptr;
	}

	ClientUdp();
	~ClientUdp();
private:
	ClientUdpImp* _imp;
	std::atomic_bool _bEnd;
	Thread* _tSend;
	Thread* _tRecv;
	BufferList _bufListSend;
	BufferList _bufListRecv;
	Buffer _bufTemp;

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

	UdpMessage* GetPopMsg() 
	{ 
		if (_listMsg.PopFront(_msgTemp))
			return &_msgTemp;
		else
			return nullptr;
	}

	std::string GetIp();
	uint16_t GetPort();

	ServerUdp();
	~ServerUdp();
private:
	ServerUdpImp* _imp;
	Thread* _t; 
	UdpMessageList _listMsg;
	UdpMessage _msgTemp;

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