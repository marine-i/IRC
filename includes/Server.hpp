#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <poll.h>
#include <vector>
#include <netinet/in.h>

class Server
{
	private:
		int			_port;
		std::string	_password;
		int			_socketfd;
		sockaddr_in	_sockadrr;
		pollfd		_pollfds;
		std::vector<pollfd> _pollFds;

		Server(const Server& other);
		Server& operator=(const Server& other);

		void	initSocket();
		void	listenPort();
		void	handlePoll();
		void	acceptNewConnection();

	public:
		Server(int port, const std::string& password);
		~Server();

		void	run();
};



#endif