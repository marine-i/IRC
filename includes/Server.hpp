#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>

class Server
{
	private:
		int			_port;
		std::string	_password;
		int			_socketfd;

		void	initSocket();

	public:
		Server(int port, const std::string& password);
		~Server();

		void	run();
};



#endif