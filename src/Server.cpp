#include "../includes/Server.hpp"

#include <iostream>
#include <sys/socket.h>
#include <stdexcept>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <string>
#include <cerrno>
#include <csignal>

volatile sig_atomic_t	g_signal = 1;

Server::Server(int port, const std::string& password) : _port(port), _password(password), _socketfd(-1){};

Server::~Server()
{
	for (size_t i = 0; i < _pollFds.size(); i++)
	{
		if (_pollFds[i].fd >= 0 && _pollFds[i].fd != _socketfd)
			close(_pollFds[i].fd);
	}
	if (_socketfd >= 0)
		close(_socketfd);

	std::cout << "[Server] byyyyyyyy " << std::endl;
}

void	Server::initSocket()
{
	_sockadrr.sin_family = AF_INET;
	_sockadrr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // La fonction htonl() convertit un entier non signé hostlong depuis l'ordre des octets de l'hôte vers celui du réseau. 
	_sockadrr.sin_port = htons(this->_port); // convertit un entier court non signé hostshort depuis l'ordre des octets de l'hôte vers celui du réseau.

	this->_socketfd = socket(_sockadrr.sin_family, SOCK_STREAM, 0);
	if (this->_socketfd == -1)
		throw std::runtime_error("[Server] Can't creat a socket");
	std::cout << "[Server] Created server socket fd: " << this->_socketfd << std::endl;

	int opt = 1;
	int sockopt = setsockopt(this->_socketfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)); // modifie les options de la socket, permet de reutiliser le meme port si on redemarre le server
	if (sockopt == -1)
		throw std::runtime_error("[Server] Setsockopt error");

	if (fcntl(this->_socketfd, F_SETFL, O_NONBLOCK) == -1) //modifie la socket pour permettre les appels non bloquant
		throw std::runtime_error("[Server] fcntl error");

	int status = bind(this->_socketfd, (struct sockaddr *)&_sockadrr, sizeof(_sockadrr)); // affect la socket du server a la struct sockaddr
	if (status == -1)
		throw std::runtime_error("[Server] Bind error");
	std::cout << "[Server] Bound socket to localhost port " << this->_port<< std::endl;
}

void	Server::listenPort()
{
	if (listen(this->_socketfd, 10) != 0)
		throw std::runtime_error("[Server] Listen error"); 
	std::cout << "[Server] Listening on port " << this->_port<< std::endl;
}

void	Server::acceptNewConnection()
{
	int	clientFd;

	clientFd = accept(_socketfd, NULL, NULL);
	if (clientFd == -1)
	{
		std::cerr << "[Server] Accept error" << std::endl;
		return ;
	}

	if (fcntl(clientFd, F_SETFL, O_NONBLOCK) == -1) //modifie la socket pour permettre les appels non bloquant
	{
		close(clientFd);
		std::cerr << "[Server] Client fcntl error" << std::endl;
		return ;
	}

	_pollfds.fd = clientFd;
	_pollfds.events = POLLIN;
	_pollFds.push_back(_pollfds);

	std::cout << "[Server] New client connected on fd: " << clientFd << std::endl;
}

void	Server::handlePoll()
{
	_pollfds.fd = _socketfd;
	_pollfds.events = POLLIN;
	_pollFds.push_back(_pollfds);

	while (g_signal)
	{
		int status = poll(&_pollFds[0], _pollFds.size(), -1);

		if (!g_signal)
			break;

		if (status == -1)
			throw std::runtime_error("[Server] Poll error");

		if (status == 0)
			continue;

		size_t nbFds =  _pollFds.size();
		for (size_t i = 0; i < nbFds; i++)
		{
			if ((_pollFds[i].revents & POLLIN) != 1) // socket pas prete a etre lu
				continue ;
			else if (_pollFds[i].fd == _socketfd) // ecoute le server
				acceptNewConnection();
		}
	}
}

void	handleSignal(int signal)
{
	(void)signal;
	g_signal = 0;
}

void	Server::run()
{
	signal(SIGINT, handleSignal);
	signal(SIGQUIT, SIG_IGN);
	initSocket();
	listenPort();
	handlePoll();

}
