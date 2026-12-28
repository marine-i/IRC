#include "Client.hpp"
#include "Server.hpp"
#include "Channel.hpp"

#include <iostream>
#include <sys/socket.h>
#include <stdexcept>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <string>
#include <cerrno>
#include <csignal>
#include <cstring>

volatile sig_atomic_t	g_signal = 1;

Server::Server(int port, const std::string& password) : _port(port), _password(password), _serverFd(-1){};

Server::~Server()
{
	for (size_t i = 0; i < _pollFds.size(); i++)
	{
		if (_pollFds[i].fd >= 0 && _pollFds[i].fd != _serverFd)
			close(_pollFds[i].fd);
	}
	if (_serverFd >= 0)
		close(_serverFd);

	std::cout << "[Server] byyyyyyyye " << std::endl;
}

const std::string&	Server::getPassword() const
{
	return _password;
}

Client*	Server::getClient(int fd)
{
	std::map<int, Client>::iterator it;
	it = _clients.find(fd);

	if (it == _clients.end())
		return NULL;

	return &it->second;
}

Channel*	Server::getChannel(const std::string& channel)
{
	std::map<std::string, Channel>::iterator it;
	it = _channels.find(channel);

	if (it == _channels.end())
		return NULL;

	return &it->second;
}

Channel&	Server::createChannel(const std::string& channel)
{
	Channel	newChannel(channel);
	_channels.insert(std::make_pair(channel, newChannel));

	return _channels.find(channel)->second;
}

void	Server::removeChannel(const std::string& channel)
{
	_channels.erase(channel);
}

void	Server::initServer()
{
	std::memset(&_serverAdrr, 0, sizeof(_serverAdrr));
	_serverAdrr.sin_family = AF_INET;
	_serverAdrr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // La fonction htonl() convertit un entier non signé hostlong depuis l'ordre des octets de l'hôte vers celui du réseau. 
	_serverAdrr.sin_port = htons(this->_port); // convertit un entier court non signé hostshort depuis l'ordre des octets de l'hôte vers celui du réseau.

	this->_serverFd = socket(_serverAdrr.sin_family, SOCK_STREAM, 0);
	if (this->_serverFd == -1)
		throw std::runtime_error("[Server] Can't creat a socket");
	std::cout << "[Server] Created server socket fd: " << this->_serverFd << std::endl;

	int opt = 1;
	int sockopt = setsockopt(this->_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)); // modifie les options de la socket, permet de reutiliser le meme port si on redemarre le server
	if (sockopt == -1)
		throw std::runtime_error("[Server] Setsockopt error");

	if (fcntl(this->_serverFd, F_SETFL, O_NONBLOCK) == -1) //modifie la socket pour permettre les appels non bloquant
		throw std::runtime_error("[Server] fcntl error");

	int status = bind(this->_serverFd, (struct sockaddr *)&_serverAdrr, sizeof(_serverAdrr)); // affect la socket du server a la struct sockaddr
	if (status == -1)
		throw std::runtime_error("[Server] Bind error");
	std::cout << "[Server] Bound socket to localhost port " << this->_port<< std::endl;
}

void	Server::listenPort()
{
	if (listen(this->_serverFd, 10) != 0)
		throw std::runtime_error("[Server] Listen error"); 
	std::cout << "[Server] Listening on port " << this->_port<< std::endl;
}

void	Server::acceptNewConnection()
{
	int	clientFd = accept(_serverFd, NULL, NULL);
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

	// Ajouter Client a map
	Client	newClient(clientFd, this);
	_clients.insert(std::make_pair(clientFd, newClient));

	pollfd	newClientPollFd;
	newClientPollFd.fd = clientFd;
	newClientPollFd.events = POLLIN;
	newClientPollFd.revents = 0;
	_pollFds.push_back(newClientPollFd);

	std::cout << "[Server] TCP connection accepted on fd: " << clientFd << std::endl;
}

void	Server::setPollout(int fd, bool enable)
{
	if (fd < 0 || fd == _serverFd)
		return;

	for (size_t i = 0; i < _pollFds.size(); i++)
	{
		if (fd == _pollFds[i].fd)
		{
			if(enable)
				_pollFds[i].events = POLLIN | POLLOUT;
			else
				_pollFds[i].events = POLLIN;
			return;
		}
	}
}

void	Server::sendToClient(int fd, const std::string& msg)
{
	std::map<int, Client>::iterator it;
	it = _clients.find(fd);

	if (it == _clients.end() || msg.empty())
		return ;

	it->second.getSendBuffer() += msg;
	setPollout(fd, true);
}

void	Server::sendToChannel(const std::string& channelName, const std::string& msg, int exeptFd)
{
	Channel* channel = getChannel(channelName);
	if (!channel)
		return;

	const std::map<int, Client*>& members = channel->getMembers();

	std::map<int, Client*>::const_iterator it;
	for (it = members.begin(); it != members.end() ; it++)
	{
		if (it->first != exeptFd)
			sendToClient(it->first, msg);
	}
}

void	Server::sendMessage(int fd)
{
	std::map<int, Client>::iterator it;
	it = _clients.find(fd);

	if (it != _clients.end())
	{
		std::string& sendMsg = it->second.getSendBuffer();
		if (sendMsg.empty())
		{
			setPollout(fd, false);
			return;
		}
		ssize_t bytesSent = send(fd, sendMsg.c_str(), sendMsg.size(), 0);
		if (bytesSent < 0)
			return;
		if (bytesSent == 0)
		{
			disconnectClient(fd);
			return;
		}
		if (bytesSent > 0)
			sendMsg.erase(0, bytesSent);
		if (sendMsg.empty())
		{
			setPollout(fd, false);
			return;
		}
	}
}

void	Server::recvMessage(int fd)
{
	char	buffer[BUFSIZE];

	ssize_t	bytesRead = recv(fd, buffer, BUFSIZE, 0);
	if (bytesRead < 0)
		return;
	else if (bytesRead == 0) // deconnection
	{
		disconnectClient(fd);
		return;
	}
	else
	{
		Client* c = getClient(fd);

		if (!c)
			return;

		c->addData(std::string(buffer, bytesRead));

		std::string line;

		while (c->getNextLine(line))
		{
			if (line.size() > 510)
			{
				disconnectClient(fd);
				return;
			}

			if (line.empty())
				continue;

			mainUser(*c, line, _password, _clients);

			if (c->wantsQuit())
			{
				disconnectClient(fd);
				return;
			}
		}

		if (c->getRecvBuffer().size() > 511)
			disconnectClient(fd);
	}
}

void	Server::disconnectClient(int fd) // ajouter channel
{
	if (fd < 0 || fd == _serverFd)
		return ;

	Client* client = getClient(fd);
	if (client)
	{
		std::map<std::string, Channel>::iterator it;
		it = _channels.begin();
		while (it != _channels.end())
		{
			it->second.removeMember(client);
			it->second.removeInvited(client);
			if (it->second.isEmpty())
			{
				std::map<std::string, Channel>::iterator rm = it;
				it++;
				_channels.erase(rm);
			}
			else
				it++;
		}
	}

	for (size_t i = 0; i < _pollFds.size(); i++)
	{
		if (fd == _pollFds[i].fd)
		{
			close(fd);
			_clients.erase(fd);
			_pollFds[i].fd = -1;
			std::cout << "[Server] Client fd " << fd << " is disconneted\n";
			return;
		}
	}
}

void Server::removeDisconnectedClients()
{
	std::vector<pollfd>::iterator it = _pollFds.begin();

	while(it != _pollFds.end())
	{
		if (it->fd == -1)
			it = _pollFds.erase(it);
		else
			it++;
	}
}

void	Server::handlePoll()
{
	_pollfds.fd = _serverFd;
	_pollfds.events = POLLIN;
	_pollfds.revents = 0;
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
			if ((_pollFds[i].revents & POLLIN) )
			{
				if (_pollFds[i].fd == _serverFd) // ecoute le server
					acceptNewConnection();
				else
					recvMessage(_pollFds[i].fd);
			}
			else if (_pollFds[i].revents & (POLLHUP | POLLERR | POLLNVAL))
				disconnectClient(_pollFds[i].fd);
			if (_pollFds[i].fd >= 0 && (_pollFds[i].revents & POLLOUT))
				sendMessage(_pollFds[i].fd);
		}
		removeDisconnectedClients();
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
	signal(SIGPIPE, SIG_IGN);
	initServer();
	listenPort();
	handlePoll();
}

Client*	Server::getClientByNickname(const std::string& nickname)
{
	return findByNick(nickname, _clients);
}

void	kick(Client &client, const std::vector<std::string> &cmds, size_t i)
{
	if(cmds.size() < i + 3)
	{
		client.queueMessage(":ircserv 461 " + client.getNickname()
			+ " KICK :Not enough parameters");
		return;
	}

	std::string chan = cmds[i + 1];
	std::string name = cmds[i + 2];
	std::string raison = client.getNickname();
	Server* server = client.getServer();
	Channel* channel = server->getChannel(chan);

	if (chan.empty() || name.empty())
	{
		client.queueMessage(":ircserv 461 " + client.getNickname()
			+ " KICK :Not enough parameters");
		return;
	}

	if (cmds.size() >= i + 4)
		raison = cmds[i + 3];

	if(!channel)
	{
		client.queueMessage(":ircserv 403 " + client.getNickname()
			+ " " + chan + " :No such channel");
		return;
	}

	if(!channel->isMember(&client))
	{
		client.queueMessage(":ircserv 442 " + client.getNickname()
			+ " " +  chan + " :You are not on that channel");
		return;
	}

	Client* target = server->getClientByNickname(name);
	if(!target)
	{
		client.queueMessage(":ircserv 401 " + client.getNickname()
			+ " " + name + " :No such nick/channel");
		return;
	}

	if(!channel->isOperator(&client))
	{
		client.queueMessage(":ircserv 482 " + client.getNickname()
			+ " " + chan + " :You are not channel operator");
		return;
	}
	if(!channel->isMember(target))
	{
		client.queueMessage(":ircserv 441 " + client.getNickname()
			+ " " + name + " " + channel->getName()
			+ " :They aren't on that channel");
		return;
	}

	std::string prefix = ":" + client.getNickname()
	+ "!" + client.getUsername()
	+ "@" + client.getHostname();

	std::string kickMsg = prefix + " KICK " + chan + " " + target->getNickname() + " :" + raison + "\r\n";
	server->sendToChannel(chan, kickMsg, -1);

	channel->removeMember(target);
	if (channel->isEmpty())
		server->removeChannel(chan);
}
