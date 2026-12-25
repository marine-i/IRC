#include "../includes/Client.hpp"

// get and set all user's info
Client::Client() :
    _fd(-1),
    _hostname("hostname"),
    _nickname(""),
    _username(""),
    _realname(""),
    _auth(false),
    _welcomeSent(false),
    _quit(false),
    _recvBuffer(""),
    _sendBuffer("")
{
}

Client::Client(int fd) :
    _fd(fd),
    _hostname("hostname"),
    _nickname(""),
    _username(""),
    _realname(""),
    _auth(false),
    _welcomeSent(false),
    _quit(false),
    _recvBuffer(""),
    _sendBuffer("")
{
}

Client::Client(const Client &user) :
    _fd(user._fd),
    _hostname(user._hostname),
    _nickname(user._nickname),
    _username(user._username),
    _realname(user._realname),
    _auth(user._auth),
    _welcomeSent(user._welcomeSent),
    _quit(user._quit),
    _recvBuffer(user._recvBuffer),
    _sendBuffer(user._sendBuffer)
{
}

Client &Client::operator=(const Client &user)
{
    if (this != &user)
    {
        _fd = user._fd;
        _hostname = user._hostname;
        _nickname = user._nickname;
        _username = user._username;
        _realname = user._realname;
        _auth = user._auth;
        _welcomeSent = user._welcomeSent;
        _quit = user._quit;
        _recvBuffer = user._recvBuffer;
        _sendBuffer = user._sendBuffer;
    }
    return (*this);
}

Client::~Client()
{

}

int Client::getFd() const
{
    return (_fd);
}

const std::string &Client::getHostname() const
{
    return (_hostname);
}

const std::string &Client::getNickname() const
{
    return (_nickname);
}

const std::string &Client::getUsername() const
{
    return (_username);
}

const std::string &Client::getRealname() const
{
    return (_realname);
}

void Client::setHostname(const std::string &host)
{
    _hostname = host;
}

void Client::setNickname(const std::string &nick)
{
    _nickname = nick;
}

void Client::setUsername(const std::string &name)
{
    _username = name;
}

void Client::setRealname(const std::string &real)
{
    _realname = real;
}

void Client::setHasPass(bool value)
{
    _auth = value;
}

bool Client::getAuth() const
{
    return (_auth);
}

void Client::modifAuth()
{
    _auth = !_auth;
}

bool Client::hasPass() const
{
    return (_auth);
}

bool Client::hasNick() const
{
    return (!_nickname.empty());
}

bool Client::hasUser() const
{
    return (!_username.empty());
}

bool Client::isRegistered() const
{
    return (_auth && hasNick() && hasUser());
}

void Client::addData(const std::string &data)
{
        _recvBuffer += data;
}

bool Client::getNextLine(std::string &line)
{
    size_t pos = _recvBuffer.find('\n');
    if (pos == std::string::npos)
        return (false);
    line = _recvBuffer.substr(0, pos);
    _recvBuffer.erase(0, pos + 1);
    if (!line.empty() && line[line.size() - 1] == '\r')
        line.erase(line.size() - 1);
    if (line.size() > 510)
        line.resize(510);
    return (true);
}

void Client::queueMessage(const std::string &msg)
{
    _sendBuffer += msg;
    _sendBuffer += "\r\n";
}

bool Client::hasPendingData() const
{
    return (!_sendBuffer.empty());
}

std::string &Client::getRecvBuffer()
{
    return (_sendBuffer);
}

void Client::setWelcomeSent(bool value)
{
    _welcomeSent = value;
}

bool Client::isWelcomeSent() const
{
    return (_welcomeSent);
}

void Client::setQuit(bool value)
{
    _quit = value;
}

bool Client::wantsQuit() const
{
    return (_quit);
}

void Client::clearOctet(size_t nb)
{
    if (nb >= _sendBuffer.size())
        _sendBuffer.clear();
    else
        _sendBuffer.erase(0, nb);
}

// split command
std::vector<std::string> splitCmds(const std::string &av)
{
     std::vector<std::string> cmds;
    std::string ss(av);
    size_t i = 0;

    if (ss[0] == '\0')
        return (cmds);
    i = 0;
    while (i < ss.size())
    {
        while (i < ss.size() && ss[i] == ' ')
        {
            i++;
            if (i == ss.size())
                return (cmds);
        }
        size_t cut = ss.find(' ', i);
        if (ss[i] == ':' && !cmds.empty())
        {
            cmds.push_back(ss.substr(i + 1));
            break;
        }
        else
            cmds.push_back(ss.substr(i,cut - i));
        i = cut;
    }
    return cmds;
}

// return the place of the command
int execCmds(std::string main_cmd)
{
    std::transform(main_cmd.begin(), main_cmd.end(), main_cmd.begin(), ::toupper);
    std::string cmdsCheck[] = {"PRIVMSG", "JOIN", "PART", "QUIT", "KICK", "INVITE", "TOPIC", "MODE",
                               "PASS", "NICK", "USER", "PING", "PONG", "CAP"};
    int total = sizeof(cmdsCheck) / sizeof(cmdsCheck[0]);
    int j = -1;

    for(int i=0; i < total; i++)
    {
        if(strcmp(main_cmd.c_str(),cmdsCheck[i].c_str()) == 0)
        {
            j = i;
            return j;
        }
    }
    return j;
}

// class command and tell if the line start with a command or a prefix
int addCmds(const std::vector<std::string> &cmds)
{
    if (cmds.empty())
        return (-1);
    if (!cmds[0].empty() && cmds[0][0] == ':')
    {
        if (cmds.size() < 2)
            return (-1);
        return (1);
    }
    return (0);
}

static std::string target(const Client &client)
{
    if (client.hasNick())
        return (client.getNickname());
    return ("*");
}

static void reply(Client &client, const std::string &code, const std::string &text)
{
    client.queueMessage(":" SERVER_NAME " " + code + " " + target(client) + " " + text);
}

static std::string lowerCmds(std::string s)
{
    for (size_t k = 0; k < s.size(); k++)
        s[k] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[k])));
    return (s);
}

static bool isValidNick(const std::string &nick)
{
    const std::string special = "[]\\`_^{|}";

    if (nick.empty() || nick.size() > NICK_MAX_LEN)
        return (false);
    for (size_t k = 0; k < nick.size(); k++)
    {
        unsigned char c = static_cast<unsigned char>(nick[k]);
        bool ok = std::isalpha(c) || special.find(nick[k]) != std::string::npos;
        if (k > 0)
            ok = ok || std::isdigit(c) || nick[k] == '-';
        if (!ok)
            return (false);
    }
    return (true);
}

static bool nickInUse(const std::string &nick, const Client &me, const std::map<int, Client> &clients)
{
    for (std::map<int, Client>::const_iterator it = clients.begin(); it != clients.end(); ++it)
    {
        if (&(it->second) != &me && lowerCmds(it->second.getNickname()) == lowerCmds(nick))
            return (true);
    }
    return (false);
}

static void notRegistered(Client &client)
{
    reply(client, "451", ":You have not registered");
}

void userRegister(Client &client)
{
    if (!client.isRegistered() || client.isWelcomeSent())
        return;
    client.setWelcomeSent(true);
    std::string mask = client.getNickname() + "!" + client.getUsername() + "@" + client.getHostname();
    reply(client, "001", ":Welcome to the Internet Relay Network " + mask);
    reply(client, "002", ":Your host is " SERVER_NAME ", running version 1.0");
    reply(client, "003", ":This server was created today");
    reply(client, "004", SERVER_NAME " 1.0 o itkol");
}

void passCmd(Client &client, const std::vector<std::string> &cmds, size_t i, const std::string &password)
{
    if (cmds.size() < i + 2)
    {
        reply(client, "461", "PASS :Not enough parameters");
        return;
    }
    if (client.isRegistered())
    {
        reply(client, "462", ":You may not reregister");
        return;
    }
    if (cmds[i + 1] != password)
    {
        reply(client, "464", ":Password incorrect");
        client.setQuit(true);
        return;
    }
    client.setHasPass(true);
    userRegister(client);
}

void nickCmd(Client &client, const std::vector<std::string> &cmds, size_t i, std::map<int, Client> &clients)
{
    if (cmds.size() < i + 2)
    {
        reply(client, "431", ":No nickname given");
        return;
    }
    const std::string &nick = cmds[i + 1];
    if (!isValidNick(nick))
    {
        reply(client, "432", nick + " :Erroneus nickname");
        return;
    }
    if (nickInUse(nick, client, clients))
    {
        reply(client, "433", nick + " :Nickname is already in use");
        return;
    }
    bool wasRegistered = client.isRegistered();
    std::string oldMask = client.getNickname() + "!" + client.getUsername() + "@" + client.getHostname();
    client.setNickname(nick);
    if (wasRegistered)
        client.queueMessage(":" + oldMask + " NICK :" + nick);
    userRegister(client);
}

void userInfoCmd(Client &client, const std::vector<std::string> &cmds, size_t i)
{
    if (cmds.size() < i + 5 || cmds[i + 1].empty())
    {
        reply(client, "461", "USER :Not enough parameters");
        return;
    }
    if (client.isRegistered())
    {
        reply(client, "462", ":You may not reregister");
        return;
    }
    client.setUsername(cmds[i + 1]);
    client.setRealname(cmds[i + 4]);
    userRegister(client);
}

void pingCmd(Client &client, const std::vector<std::string> &cmds, size_t i)
{
    if (cmds.size() < i + 2)
    {
        reply(client, "409", ":No origin specified");
        return;
    }
    client.queueMessage(":" SERVER_NAME " PONG " SERVER_NAME " :" + cmds[i + 1]);
}

// quit a bien faire et ajouter au serveur et bien verifier les pipes tourne en boucle malgre le quit irssi (broken pipe) write failed (0/2)
// commande apres passe peut etre pas de return
void quitCmd(Client &client, const std::vector<std::string> &cmds, size_t i) 
{
    std::string reason = "Client Quit";
    if (cmds.size() >= i + 2)
        reason = cmds[i + 1];
    client.queueMessage("ERROR :Closing Link: " + client.getHostname() + " (" + reason + ")");
    client.setQuit(true);
}

static Client *findByNick(const std::string &nick, std::map<int, Client> &clients)
{
    for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); ++it)
    {
        if (it->second.hasNick() && lowerCmds(it->second.getNickname()) == lowerCmds(nick))
            return (&(it->second));
    }
    return (NULL);
}

void privmsg(Client &client, const std::vector<std::string> &cmds, size_t i,
             std::map<int, Client> &clients, std::map<std::string, Channel> &channels)
{
    
    if (cmds.size() < i + 2 || cmds[i + 1].empty())
    {
        reply(client, "411", ":No recipient given (PRIVMSG)");
        return;
    }
    if (cmds.size() < i + 3 || cmds[i + 2].empty())
    {
        reply(client, "412", ":No text to send");
        return;
    }
    std::string mask = client.getNickname() + "!" + client.getUsername() + "@" + client.getHostname();
    std::stringstream targets(cmds[i + 1]);
    std::string name;
    while (std::getline(targets, name, ','))
    {
        if (name.empty())
            continue;
        if (name[0] == '#' || name[0] == '&')
        {
            std::map<std::string, Channel>::iterator it = channels.find(name);
            if (it == channels.end())
            {
                reply(client, "403", name + " :No such channel");
                continue;
            }
            Channel &chan = it->second;
            if (!chan.isMember(&client))
            {
                reply(client, "404", name + " :Cannot send to channel");
                continue;
            }
            const std::map<int, Client*> &members = chan.getMembers();
            for (std::map<int, Client*>::const_iterator mit = members.begin(); mit != members.end(); ++mit)
            {
                if (mit->first != client.getFd())
                    mit->second->queueMessage(":" + mask + " PRIVMSG " + name + " :" + cmds[i + 2]);
            }
            continue;
        }
        Client *dest = findByNick(name, clients);
        if (!dest)
            reply(client, "401", name + " :No such nick/channel");
        else
            dest->queueMessage(":" + mask + " PRIVMSG " + name + " :" + cmds[i + 2]);
    }
}

void join(Client &, const std::vector<std::string> &, size_t)
{

}
void part(Client &, const std::vector<std::string> &, size_t)
{

}

void kick(Client &, const std::vector<std::string> &, size_t)
{

}
void invite(Client &, const std::vector<std::string> &, size_t)
{

}

void mode(Client &, const std::vector<std::string> &, size_t)
{

}
void topic(Client &, const std::vector<std::string> &, size_t)
{

}

void    userCmd(Client &client, const std::vector<std::string> &cmds, size_t i,
                const std::string &password, std::map<int, Client> &clients, std::map<std::string, Channel> &channels)
{
    int nb = execCmds(cmds[i]);

    if (nb == -1)
    {
        reply(client, "421", cmds[i] + " :Unknown command");
        return;
    }
    if (!client.isRegistered() && nb != 3 && nb < 8)
    {
        notRegistered(client);
        return;
    }
    if (nb == 0)
        privmsg(client, cmds, i, clients, channels);
    else if (nb == 1)
        join(client, cmds, i);
    else if (nb == 2)
        part(client, cmds, i);
    else if (nb == 3)
        quitCmd(client, cmds, i);
    else if (nb == 4)
        kick(client, cmds, i);
    else if (nb == 5)
        invite(client, cmds, i);
    else if (nb == 6)
        topic(client, cmds, i);
    else if (nb == 7)
        mode(client, cmds, i);
    else if (nb == 8)
        passCmd(client, cmds, i, password);
    else if (nb == 9)
        nickCmd(client, cmds, i, clients);
    else if (nb == 10)
        userInfoCmd(client, cmds, i);
    else if (nb == 11)
        pingCmd(client, cmds, i);
}

void mainUser(Client &client, const std::string &line,
              const std::string &password, std::map<int, Client> &clients, std::map<std::string, Channel> &channels)
{
    std::vector<std::string> cmds = splitCmds(line);
    int i = addCmds(cmds);

    if (i < 0)
        return;
    userCmd(client, cmds, static_cast<size_t>(i), password, clients,channels);
}