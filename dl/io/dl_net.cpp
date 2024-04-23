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

			tcp::socket s{ _imp->_ioContext };
			connect(s, vec_ed);

			return true;
		}
		catch (std::exception& e)
		{
			log_err("{}", e.what());
		}
		return false;
	}
	//--------------------------------------Server-----------------------------------
	// 一个连接
	class ServerConnect
	{
	public:
		ServerConnect(io_context& context) :
			_socket{ context }
		{

		}
		void Start() {}
		tcp::socket _socket;
		Buffer _buf;
	};
	// 服务器s
	class ServerImp
	{
	public:
		io_context _ioContext;
		tcp::acceptor _acceptor;
		std::list<ServerConnect*> _allConnect;

		ServerImp() :
			_acceptor{ _ioContext , tcp::endpoint{tcp::v4(), 7001} }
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
		_imp->_ioContext.run();
	}

	Server::Server()
	{
		_imp = new ServerImp;
	}

	Server::~Server()
	{
		delete _imp;
	}

}