#include "../includes/Server.hpp"

#include <iostream>
#include <sys/socket.h>
#include <stdexcept>
#include <netinet/in.h>
// #include <unistd.h>
#include <fcntl.h>

 #include <string.h>
 #include <cerrno>
//  #include <string>

Server::Server(int port, const std::string& password) : _port(port), _password(password), _socketfd(-1){};
Server::~Server(){};

void	Server::initSocket()
{
	struct sockaddr_in sa;

	sa.sin_family = AF_INET;
	sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // La fonction htonl() convertit un entier non signé hostlong depuis l'ordre des octets de l'hôte vers celui du réseau. 
	sa.sin_port = htons(this->_port); // convertit un entier court non signé hostshort depuis l'ordre des octets de l'hôte vers celui du réseau.

	this->_socketfd = socket(sa.sin_family, SOCK_STREAM, 0);
	if (this->_socketfd == -1)
		throw std::runtime_error("[Server] Can't creat a socket");
	std::cout << "[Server] Created server socket fd: " << this->_socketfd << std::endl;

	int opt = 1;
	int sockopt = setsockopt(this->_socketfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)); // modifie les options de la socket, permet de reutiliser le meme port si on redemarre le server
	if (sockopt == -1)
		throw std::runtime_error("[Server] Setsockopt error");

	if (fcntl(this->_socketfd, F_SETFL, O_NONBLOCK) == -1) //modifie la socket pour permettre les appels non bloquant
		throw std::runtime_error("[Server] fcntl error");

	int status = bind(this->_socketfd, (struct sockaddr *)&sa, sizeof(sa)); // affect la socket du server a la struct sockaddr
	if (status == -1)
		throw std::runtime_error(std::string("[Server] Bind error: ") + strerror(errno));
	std::cout << "[Server] Bound socket to localhost port " << this->_port<< std::endl;
}

void	Server::listenPort()
{
	if (listen(this->_socketfd, 10) != 0)
		throw std::runtime_error(std::string("[Server] Listen error: ") + strerror(errno));
	std::cout << "[Server] Listening on port " << this->_port<< std::endl;
}

void	Server::run()
{
	initSocket();
	listenPort();
}
