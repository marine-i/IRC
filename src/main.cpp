//#include <Server.hpp>
//#include <iostream>
//#include <sstream>
//#include <exception>
//#include <csignal>

//int	parsePort(std::string portValue)
//{
//	int	port;

//	if (portValue.empty())
//		throw std::runtime_error("Error : Empty port");
	
//	std::size_t found = portValue.find('+');
//	if (found != std::string::npos)
//		throw std::runtime_error("Error : Invalid port");

//	std::stringstream ss(portValue);
//	if (!(ss >> port) || !ss.eof() || port <= 0 || port > 65535)
//		throw std::runtime_error("Error : Invalid port");

//	return (port);
//}

//void	checkPassword(std::string passwordValue)
//{
//	if (passwordValue.empty())
//		throw std::runtime_error("Error : Empty password");
	
//	if (passwordValue.length() >= 100)
//		throw std::runtime_error("Error : Password too long");
	
//	std::string whitespaces(" \t\f\v\n\r");
//	if (passwordValue.find_first_of(whitespaces) != std::string::npos)
//		throw std::runtime_error("Error : Invalid password");
//}

//int main(int ac, char **av)
//{
//	try
//	{
//		if (ac != 3)
//		{
//			std::cerr << "Error : ./ircserv port password" << std::endl;
//			return 1;
//		}

//		int port = parsePort(av[1]);

//		std::string	password(av[2]);
//		checkPassword(password);
	
//		Server server(port, password);
//		server.run();
//	}
//	catch(const std::exception& e)
//	{
//		std::cerr << e.what() << '\n';
//		return 1;
//	}
//	return 0;
//}


#include "Channel.hpp"
#include "Client.hpp"
#include <iostream>
#include <cassert>

int main()
{
    Client alice(4);
    Client bob(5);
    Client david(6);

    Channel channel("#general");

    // ===== TEST 1 : INITIALISATION =====

    assert(channel.getName() == "#general");
    assert(channel.isEmpty());
    assert(!channel.isInviteOnly());
    assert(!channel.isTopicRestricted());
    assert(!channel.haskey());
    assert(!channel.hasUserLimit());
    assert(!channel.isFull());
    assert(channel.getTopic().empty());

    std::cout << "Initialization OK" << std::endl;

    // ===== TEST 2 : MEMBERS =====

    assert(!channel.addMember(NULL));
    assert(channel.addMember(&alice));
    assert(channel.isOperator(&alice));
    assert(!channel.addMember(&alice));

    assert(channel.addMember(&bob));
    assert(channel.isMember(&bob));
    assert(!channel.isOperator(&bob));
    assert(channel.getMembers().size() == 2);

    std::cout << "Members OK" << std::endl;

    // ===== TEST 3 : OPERATORS =====

    assert(!channel.addOperator(&david));
    assert(!channel.addOperator(NULL));

    assert(channel.addOperator(&bob));
    assert(channel.isOperator(&bob));
    assert(!channel.addOperator(&bob));

    assert(channel.removeOperator(&bob));
    assert(!channel.removeOperator(&bob));
    assert(channel.isMember(&bob));

    std::cout << "Operators OK" << std::endl;

    // ===== TEST 4 : INVITATIONS =====

    assert(!channel.addInvited(&alice));
    assert(!channel.addInvited(NULL));

    assert(channel.addInvited(&david));
    assert(!channel.addInvited(&david));
    assert(channel.isInvited(&david));

    assert(channel.removeInvited(&david));
    assert(!channel.removeInvited(&david));

    assert(channel.addInvited(&david));
    assert(channel.addMember(&david));
    assert(!channel.isInvited(&david));

    std::cout << "Invitations OK" << std::endl;

    // ===== TEST 5 : TOPIC =====

    channel.setTopic("Bienvenue sur #general");
    assert(channel.getTopic() == "Bienvenue sur #general");

    std::cout << "Topic OK" << std::endl;

    // ===== TEST 6 : MODE I =====

    channel.setInviteOnly(true);
    assert(channel.isInviteOnly());

    channel.setInviteOnly(false);
    assert(!channel.isInviteOnly());

    std::cout << "Mode I OK" << std::endl;

    // ===== TEST 7 : MODE T =====

    channel.setTopicRestricted(true);
    assert(channel.isTopicRestricted());

    channel.setTopicRestricted(false);
    assert(!channel.isTopicRestricted());

    std::cout << "Mode T OK" << std::endl;

    // ===== TEST 8 : MODE K =====

    channel.setKey("secret42");
    assert(channel.haskey());
    assert(channel.getKey() == "secret42");

    channel.removeKey();
    assert(!channel.haskey());

    std::cout << "Mode K OK" << std::endl;

    // ===== TEST 9 : MODE L =====

    channel.setUserLimit(4);
    assert(!channel.isFull());

    channel.setUserLimit(3);
    assert(channel.getUserLimit() == 3);
    assert(channel.hasUserLimit());
    assert(channel.isFull());

    channel.setUserLimit(2);
    assert(channel.isFull());

    channel.removeUserLimit();
    assert(!channel.hasUserLimit());
    assert(!channel.isFull());

    std::cout << "Mode L OK" << std::endl;

    // ===== TEST 10 : REMOVE MEMBERS =====

    assert(channel.removeMember(&alice));
    assert(!channel.isOperator(&alice));
    assert(!channel.isEmpty());
    assert(!channel.removeMember(&alice));

    assert(channel.removeMember(&bob));
    assert(channel.removeMember(&david));
    assert(channel.isEmpty());

    std::cout << "Remove members OK" << std::endl;

    std::cout << "\nALL TESTS PASSED!" << std::endl;

    return 0;
}