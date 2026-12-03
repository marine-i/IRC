#include "../includes/Server.hpp"

#include <iostream>
#include <sstream>
#include <sys/socket.h>
#include <exception>
#include <stdexcept>


Server::Server(int port, const std::string& password) : _port(port), _password(password), _socketfd(-1){};
Server::~Server(){}

void	Server::initSocket()
{
	std::cout << "coucou\n";
}

void	Server::run()
{
	initSocket();
}
