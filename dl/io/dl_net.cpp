#include "dl_net.h"

#include <asio.hpp>
using asio::ip::tcp;

namespace dl
{
Network* g_net;

class ClientImp
{
public:
	asio::io_context _ioContext;
	tcp::socket _socket;

	ClientImp() :
		_socket{ _ioContext }
	{}
};

std::string Network::GetHostName()
{
	return asio::ip::host_name();
}

std::vector<std::string> Network::GetIpAddressLocal(bool ipv4 /*= true*/)
{
	std::vector<std::string> ret;

	asio::io_service io_service;
	tcp::resolver resolver(io_service);
	tcp::resolver::query query(asio::ip::host_name(), "");
	tcp::resolver::iterator endpoint_iterator = resolver.resolve(query);
	tcp::resolver::iterator end;

	for (; endpoint_iterator != end; ++endpoint_iterator)
	{
		asio::ip::basic_endpoint<tcp> ep = endpoint_iterator->endpoint();
		if (!ep.address().is_loopback()
			&& ep.address().is_v4() == ipv4)
		{
			ret.push_back(ep.address().to_string());
		}
	}
	return ret;
}

bool Client::Connent()
{
	try
	{
		tcp::resolver r{ _imp->_ioContext };
		tcp::resolver::query q{ "127.0.0.1", "7000" };
		tcp::resolver::results_type vec_ed =
			r.resolve(q);

		connect(_imp->_socket, vec_ed);

		_t = g_thread->Create();
		_t->Start(_thread_run, this);

		return true;
	}
	catch (std::exception& e)
	{
		log_err("{}", dl::CodeCvt::Utf8ToMultiByte(e.what()));
	}
	return false;
}

void Client::Send(BufferView buf)
{
	if (_mutexSend.try_lock())
	{
		_listSend.splice(_listSend.begin(), _listSendTemp);
		_listSend.push_back(CreateBuffer(buf));
		_mutexSend.unlock();
		return;
	}
	_listSendTemp.push_back(CreateBuffer(buf));
}

Client::Client() :
	_t{ nullptr },
	_bEnd{ false }
{
	_imp = new ClientImp;
}

Client::~Client()
{
	_bEnd = true;
	delete _t;
	delete _imp;
}

void Client::_thread_run(void* p)
{
	//-----------------------子线程----------------------------
	Client* c = (Client*)p;
	
	while (!c->_bEnd)
	{
		c->_mutexSend.lock();
		if (c->_listSend.empty())
		{
			c->_mutexSend.unlock();
			continue;
		}
		//
		std::error_code ec;

		Buffer& buf = c->_listSend.front();
		MsgHead head;
		head._magic = NETWORK_MESSAGE_TAG;
		head._size = (uint32_t)buf.size();
		head._check = 0;
		head._compress = 0;

		asio::write(c->_imp->_socket, asio::buffer(&head, sizeof(MsgHead)));
		size_t size = asio::write(c->_imp->_socket, asio::buffer(buf));
		assert(size == c->_listSend.front().size());
		c->_listSend.pop_front();
		c->_mutexSend.unlock();
		//std::this_thread::sleep_for(std::chrono::milliseconds(0));
	}
}

//--------------------------------------Server-----------------------------------
// 一个连接
class ServerConnect
{
public:
	ServerConnect(asio::io_context& context) :
		_socket{ context }
	{
		_buf.resize(1024);
		_read_head();
	}
	void Start() {}
	tcp::socket _socket;
	MsgHead _head;
	Buffer _buf;
private:
	void _read_head()
	{
		// 读头
		asio::async_read(_socket, asio::buffer(&_head, sizeof(MsgHead)),
			[&](asio::error_code ec, size_t size)
			{
				if (size == 0)
				{
					_read_head();
					return;
				}
				if (_head._magic != NETWORK_MESSAGE_TAG)
				{
					log_warn("不合法的包：{}", _head._magic);
					return;
				}
				log_msg("包大小：{}", _head._size);
				_read_tail(_head._size);
			});
	}
	void _read_tail(uint32_t size)
	{
		_buf.resize(size);
		asio::async_read(_socket, asio::buffer(_buf.data(), size),
			[&](asio::error_code ec, size_t s)
			{
				assert(s == size);
				log_msg("{}", to_string(_buf));
				_read_head();
			});
	}
};
// 服务器s
class ServerImp
{
public:
	asio::io_context _ioContext;
	tcp::acceptor _acceptor;
	std::list<ServerConnect*> _allConnect;

	ServerImp() :
		_acceptor{ _ioContext , tcp::endpoint{tcp::v4(), 7000} }
	{

	}
	~ServerImp()
	{
		_ioContext.stop();
		for (auto& iter : _allConnect)
		{
			delete iter;
		}
	}

	bool _bind()
	{
		_acceptor = { _ioContext, tcp::endpoint{tcp::v4(), 13} };
	}

	bool _accept()
	{
		try
		{
			// 创建一个待连接
			ServerConnect* sc = new ServerConnect(_ioContext);
			_allConnect.push_back(sc);
				
			// 异步accept
			_acceptor.async_accept(sc->_socket, 
				std::bind(&ServerImp::_accept_handler, this, sc, std::placeholders::_1));
			return true;
		}
		catch (std::exception& e)
		{
			log_err("{}", e.what());
		}
		return false;
	}

	void _accept_handler(ServerConnect* sc, const std::error_code& ec)
	{
		if (!ec)
		{
			sc->Start();
		}

		_accept();
	}
};

//-------------------------------Server-------------------------------
bool Server::Accept()
{
	try
	{
		_imp->_accept();
		return true;
	}
	catch (std::exception& e)
	{
		log_err("{}", e.what());
	}
	return false;
}

void Server::Run()
{
	_t = g_thread->Create();
	_t->Start(_thread_run, this);
}

Server::Server() :
	_t{ nullptr }
{
	_imp = new ServerImp;
}

Server::~Server()
{
	delete _imp;
	delete _t;
}

void Server::_thread_run(void* p)
{
	//-----------------------子线程----------------------------
	Server* s = (Server*)p;
	s->_imp->_ioContext.run();
}

}