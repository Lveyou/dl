#include "dl_net.h"

#include <asio.hpp>
using namespace asio;
using ip::tcp;

namespace dl
{
	Network* g_net;

	class ClientImp
	{
	public:
		io_context _ioContext;
		tcp::socket _socket;

		ClientImp() :
			_socket{ _ioContext }
		{}
	};

	std::string Network::GetHostName()
	{
		return ip::host_name();
	}

	std::vector<std::string> Network::GetIpAddressLocal(bool ipv4 /*= true*/)
	{
		std::vector<std::string> ret;

		io_service io_service;
		tcp::resolver resolver(io_service);
		tcp::resolver::query query(ip::host_name(), "");
		tcp::resolver::iterator endpoint_iterator = resolver.resolve(query);
		tcp::resolver::iterator end;

		for (; endpoint_iterator != end; ++endpoint_iterator)
		{
			ip::basic_endpoint<tcp> ep = endpoint_iterator->endpoint();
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
		_listSend.push_back(CreateBuffer(buf));
	}

	Client::Client()
	{
		_imp = new ClientImp;
	}

	Client::~Client()
	{
		delete _imp;
	}

	void Client::_thread_run(void* p)
	{
		//-----------------------子线程----------------------------
		Client* c = (Client*)p;
		while (true)
		{
			std::error_code ec;
			size_t size = c->_imp->_socket.write_some(asio::buffer("xxx"), ec);
			std::this_thread::sleep_for(std::chrono::seconds(1));
		}
	}

	//--------------------------------------Server-----------------------------------
	const
	// 一个连接
	class ServerConnect
	{
	public:
		ServerConnect(io_context& context) :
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
				[&](error_code ec, size_t size)
				{
					log_msg("头数据：{}", _head._pad);
					_read_tail();
				});
		}
		void _read_tail()
		{

		}
	};
	// 服务器s
	class ServerImp
	{
	public:
		io_context _ioContext;
		tcp::acceptor _acceptor;
		std::list<ServerConnect*> _allConnect;

		ServerImp() :
			_acceptor{ _ioContext , tcp::endpoint{tcp::v4(), 7000} }
		{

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

	Server::Server()
	{
		_imp = new ServerImp;
	}

	Server::~Server()
	{
		delete _imp;
	}

	void Server::_thread_run(void* p)
	{
		//-----------------------子线程----------------------------
		Server* s = (Server*)p;
		s->_imp->_ioContext.run();
	}

}