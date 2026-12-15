#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <algorithm>
#include <cctype>


struct Message
{
    std::string                 prefix;
    // std::string                 upper_cmds;
    std::vector<std::string>    cmds;
};
std::vector<std::string> split_cmds(const std::string &av);
int     exec_cmds(std::string main_cmd);
int     add_cmds(std::vector<std::string> cmds);
void    user_list();
void    user_register();
void    quit_cmd();
void    privmsg();
void    join();
void    part();
void    kick();
void    invite();
void     mode();
void    topic();
void    error();
void    user_cmd(std::vector<std::string> cmds, int i);
void    main_user(char **av);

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