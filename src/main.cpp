#include "../includes/Client.hpp"
#include "../includes/Server.hpp"
#include <iostream>
#include <sstream>
#include <exception>
#include <csignal>

int	parsePort(std::string portValue)
{
	int	port;

	if (portValue.empty())
		throw std::runtime_error("Error : Empty port");
	
	std::size_t found = portValue.find('+');
	if (found != std::string::npos)
		throw std::runtime_error("Error : Invalid port");

	std::stringstream ss(portValue);
	if (!(ss >> port) || !ss.eof() || port <= 0 || port > 65535)
		throw std::runtime_error("Error : Invalid port");

	return (port);
}

void	checkPassword(std::string passwordValue)
{
	if (passwordValue.empty())
		throw std::runtime_error("Error : Empty password");
	
	if (passwordValue.length() >= 100)
		throw std::runtime_error("Error : Password too long");
	
	std::string whitespaces(" \t\f\v\n\r");
	if (passwordValue.find_first_of(whitespaces) != std::string::npos)
		throw std::runtime_error("Error : Invalid password");
}

int main(int ac, char **av)
{
	main_user(av);
	(void) ac;
	// try
	// {
	// 	if (ac != 3)
	// 	{
	// 		std::cerr << "Error : ./ircserv port password" << std::endl;
	// 		return 1;
	// 	}

	// 	int port = parsePort(av[1]);

	// 	std::string	password(av[2]);
	// 	checkPassword(password);
	
	// 	Server server(port, password);
	// 	server.run();
	// }
	// catch(const std::exception& e)
	// {
	// 	std::cerr << e.what() << '\n';
	// 	return 1;
	// }
	return 0;
}