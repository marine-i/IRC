#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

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