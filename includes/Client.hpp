#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <algorithm>
#include <cctype>
#include <map>

#define SERVER_NAME     "ircserv"
#define NICK_MAX_LEN    30

class Client
{
    private:
    int         _fd;
    std::string _hostname;
    std::string _nickname;
    std::string _username;
    std::string _realname;
    bool        _auth;
    bool        _welcomeSent;
    bool        _quit;
    std::string _recvBuffer;
    std::string _sendBuffer;


    public:
    Client();
    Client(int fd);
    Client(const Client &user);
    Client &operator=(const Client &user);
    ~Client();
    void                setHostname(const std::string &host);
    void                setNickname(const std::string &nick);
    void                setUsername(const std::string &name);
    void                setRealname(const std::string &real);
    void                setHasPass(bool value);
    bool                getAuth() const;
    void                modifAuth();
    bool                hasPass() const;
    bool                hasNick() const;
    bool                hasUser() const;
    bool                isRegistered() const;
    void                setWelcomeSent(bool value);
    bool                isWelcomeSent() const;
    void                setQuit(bool value);
    bool                wantsQuit() const;
    void                addData(const std::string &data);
    bool                getNextLine(std::string &line);
    void                queueMessage(const std::string &msg);
    bool                hasPendingData() const;
    const std::string   &getSendBuffer() const;
    void                clearOctet(size_t nb);
    int                 getFd() const;
    const std::string&  getHostname() const;
    const std::string&  getNickname() const;
    const std::string&  getUsername() const;
    const std::string&  getRealname() const;
};

std::vector<std::string> splitCmds(const std::string &av);
int                      execCmds(std::string main_cmd);
int                      addCmds(const std::vector<std::string> &cmds);
void                     userCmd(Client &client, const std::vector<std::string> &cmds, size_t i,
                                 const std::string &password, std::map<int, Client> &clients);
void                     mainUser(Client &client, const std::string &line,
                                  const std::string &password, std::map<int, Client> &clients);

void                     userRegister(Client &client);
void                     passCmd(Client &client, const std::vector<std::string> &cmds, size_t i,
                                 const std::string &password);
void                     nickCmd(Client &client, const std::vector<std::string> &cmds, size_t i,
                                 std::map<int, Client> &clients);
void                     userInfoCmd(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     pingCmd(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     quitCmd(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     privmsg(Client &client, const std::vector<std::string> &cmds, size_t i,
                                 std::map<int, Client> &clients);
void                     join(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     part(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     kick(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     invite(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     mode(Client &client, const std::vector<std::string> &cmds, size_t i);
void                     topic(Client &client, const std::vector<std::string> &cmds, size_t i);

//class Marine
class Client
{
    private:
        int         _fd;
        std::string _recvBuffer;
        std::string _sendBuffer;
		bool		_auth;

    public:
        Client(int fd) : _fd(fd), _auth(false) {}

        int getFd() const
        {
            return _fd;
        }

        std::string& getRecvBuffer()
        {
            return _recvBuffer;
        }

		bool getAuth()
		{
			return _auth;
		}

		void modifAuth()
		{
			_auth = !_auth;
		}

        std::string& getSendBuffer()
        {
            return _sendBuffer;
        }
};


#endif