#ifndef SERVER_HPP
#define SERVER_HPP

#define BUFSIZE 1024

#include "Channel.hpp"
#include "Client.hpp"

#include <string>
#include <poll.h>
#include <vector>
#include <map>
#include <netinet/in.h>

class Client;
class Channel;

class Server
{
	private:
		int								_port;
		std::string						_password;
		int								_serverFd;
		sockaddr_in						_serverAdrr;
		pollfd							_pollfds;
		std::vector<pollfd>				_pollFds;
		std::map<int, Client>			_clients;
		std::map<std::string, Channel>	_channels;

		Server(const Server& other);
		Server& operator=(const Server& other);

		void	initServer();
		void	listenPort();
		void	handlePoll();
		void	acceptNewConnection();
		void	recvMessage(int fd);
		void	disconnectClient(int fd);
		void	removeDisconnectedClients();
		void	handleMessage(int fd, std::string& msg);
		void	setPollout(int fd, bool enable);
		void	sendMessage(int fd);
		

	public:
		Server(int port, const std::string& password);
		~Server();

		void				run();
		void				sendToClient(int fd, const std::string& msg);
		const std::string&	getPassword() const;
		Client*				getClient(int fd);
		Channel*			getChannel(const std::string& channel);
		Channel&			createChannel(const std::string& channel);
		void				removeChannel(const std::string& channel);
		void				sendToChannel(const std::string& channelName, const std::string& msg, int exeptFd);
		Client*				getClientByNickname(const std::string& nickname);

};



#endif