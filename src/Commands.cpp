#include "Channel.hpp"
#include "Client.hpp"
#include "Server.hpp"

void cmdJoin(Client &client, const std::vector<std::string> &cmds, size_t i)
{
	if(cmds.size() < i + 2)
	{
		client.queueMessage(":ircserv 461 " + client.getNickname()
			+ " JOIN :Not enough parameters");
		return;
	}

	std::string channelName = cmds[i + 1];
	std::string key;

	if(cmds.size() > i + 2)
		key =cmds[i + 2];

	if(channelName.empty() || channelName[0] != '#')
	{
		client.queueMessage(":ircserv 403 " + client.getNickname()
			+ " " +  channelName + " :No such channel");
		return;
	}
	
	Server* server = client.getServer();
	Channel* channel = server->getChannel(channelName);
	
	if(!channel)
		channel = &server->createChannel(channelName);

	if(channel->isMember(&client))
		return;
	//check mode +i
	if(channel->isInviteOnly() && !channel->isInvited(&client))
	{
		client.queueMessage(":ircserv 473 " + client.getNickname()
			+ " " +  channelName + " :Cannot join channel (+i)");
		return;
	}
	//check mode +k
	if(channel->haskey() && channel->getKey() != key)
	{
		client.queueMessage(":ircserv 475 " + client.getNickname()
			+ " " +  channelName + " :Cannot join channel (+k)");
		return;
	}
	//check mode +l 
	if(channel->isFull())
	{
		client.queueMessage(":ircserv 471 " + client.getNickname()
			+ " " +  channelName + " :Cannot join channel (+l)");
		return;
	}

	if(!channel->addMember(&client))
		return;

	std::string prefix = ":" + client.getNickname()
    + "!" + client.getUsername()
    + "@" + client.getHostname();

	//send notification to client
	std::string joinMsg = prefix + " JOIN " + channelName + "\r\n";
	server->sendToChannel(channelName, joinMsg, -1);

	//send the topic
	if(channel->getTopic().empty())
	{
		client.queueMessage(":ircserv 331 " + client.getNickname()
			+ " " +  channelName + " :No topic is set");
	}
	else
	{
		client.queueMessage(":ircserv 332 " + client.getNickname()
			+ " " +  channelName + " :" + channel->getTopic());
	}
	
	//build the members list
	std::string nameList;
	std::map<int, Client*>::const_iterator it;
	const std::map<int, Client*>& members = channel->getMembers();

	for(it = members.begin(); it != members.end(); ++it)
	{
		if(it != members.begin())
			nameList += " " ;
		
		if(channel->isOperator(it->second))
			nameList += "@";

		nameList += it->second->getNickname();
	}
	
	//send members list to client
	client.queueMessage(":ircserv 353 " + client.getNickname()
		+ " = " +channelName + " :" + nameList);

	client.queueMessage(":ircserv 366 " + client.getNickname()
		+ " = " +channelName + " :End of the /NAMES list");
}


void cmdInvite(Client &client, const std::vector<std::string> &cmds, size_t i)
{
	if(cmds.size() < i + 3)
	{
		client.queueMessage(":ircserv 461 " + client.getNickname()
			+ " INVITE :Not enough parameters");
		return;
	}

	std::string nickname = cmds[i + 1];	
	std::string channelName = cmds[i + 2];	
	Server* server = client.getServer();

    // Find channel (403)
	Channel *channel = server->getChannel(channelName);
	if(!channel)
	{
		client.queueMessage(":ircserv 403 " + client.getNickname()
			+ " " + channelName + " :No such channel");
		return;
	}

    // Find target client (401)

	Client* target = server->getClientByNickname(nickname);
	if(!target)
	{
		client.queueMessage(":ircserv 401 " + client.getNickname()
			+ " " + nickname + " :No such nick/channel");
		return;
	}

	if(!channel->isMember(&client))
	{
		client.queueMessage(":ircserv 442 " + client.getNickname()
			+ " " + channelName + " :You are not on that channel");
		return;
	}

	if(channel->isMember(target))
	{
		client.queueMessage(":ircserv 443 " + client.getNickname()
			+ " " + target->getNickname() + " " + channelName + 
			" :is already on channel");
		return;
	}
	
	if(channel->isInviteOnly() && !channel->isOperator(&client))
	{
		client.queueMessage(":ircserv 482 " + client.getNickname()
			+ " " + channelName + " :You are not channel operator");
		return;
	}

	if(!channel->addInvited(target))
		return;

// Send confirmation to the inviter
	client.queueMessage(":ircserv 341 " + client.getNickname()
		+ " " + target->getNickname() + " " + channelName);

// Build the prefix
	std::string prefix = ":" + client.getNickname()
    + "!" + client.getUsername()
    + "@" + client.getHostname();

// Send invitation to the target
	target->queueMessage(prefix + " INVITE " + target->getNickname()
	+ " :" + channelName);
}


void cmdTopic(Client &client, const std::vector<std::string> &cmds, size_t i)
{
	if(cmds.size() < i + 2)
	{
		client.queueMessage(":ircserv 461 " + client.getNickname()
			+ " TOPIC :Not enough parameters");
		return;
	}

	std::string channelName = cmds[i + 1];
	Server* server = client.getServer();
	Channel* channel = server->getChannel(channelName);
	
	if(!channel)
	{
		client.queueMessage(":ircserv 403 " + client.getNickname()
			+ " " +  channelName + " :No such channel");
		return;
	}

	if(!channel->isMember(&client))
	{
		client.queueMessage(":ircserv 442 " + client.getNickname()
			+ " " +  channelName + " :You are not on that channel");
		return;
	}

	if(cmds.size() < i + 3)
	{
		// Read the current topic
		if(channel->getTopic().empty())
		{
			client.queueMessage(":ircserv 331 " + client.getNickname()
				+ " " +  channelName + " :No topic is set");
		}
		else
		{
			client.queueMessage(":ircserv 332 " + client.getNickname()
				+ " " +  channelName + " :" + channel->getTopic());
		}
		return;
	}

	// Check mode +t and operator permissions
	if(channel->isTopicRestricted() && !channel->isOperator(&client))
	{
			client.queueMessage(":ircserv 482 " + client.getNickname()
				+ " " +  channelName + " :You are not channel operator");
			return;
	}
	// Set the new topic
	channel->setTopic(cmds[i + 2]);

	
	// Notify all members
	std::string prefix = ":" + client.getNickname()
    + "!" + client.getUsername()
    + "@" + client.getHostname();

	//send notification to client
	std::string topicMsg = prefix + " TOPIC " +channelName + " :" 
		+ channel->getTopic() + "\r\n";
	server->sendToChannel(channelName, topicMsg, -1);
}

//AJOUTER L'AFFICHAGE DES OPERATEURS
static void displayChannelModes(Client &client, Channel &channel)
{
    std::string modes = "+";
    std::string params;

    if(channel.isInviteOnly())
        modes += "i";

    if(channel.isTopicRestricted())
        modes += "t";

    if(channel.haskey())
    {
        modes += "k";
        if(channel.isOperator(&client))
            params += " " + channel.getKey();
        else
            params += " *";
    }

    if(channel.hasUserLimit())
    {
        modes += "l";

        std::ostringstream limitStream;
        limitStream << channel.getUserLimit();
        params += " " + limitStream.str();
    }

	if(channel.isOperator(&client))
        modes += "o";

    client.queueMessage(":ircserv 324 " + client.getNickname()
        + " " + channel.getName() + " " + modes + params);
}

static bool checkModePermissions(Client &client, Channel &channel)
{
    if(!channel.isMember(&client))
    {
        client.queueMessage(":ircserv 442 " + client.getNickname()
            + " " + channel.getName() + " :You are not on that channel");
        return false;
    }

    if(!channel.isOperator(&client))
    {
        client.queueMessage(":ircserv 482 " + client.getNickname()
            + " " + channel.getName() + " :You are not channel operator");
        return false;
    }

    return true;
}

static bool handleModeKey(Client &client, Channel &channel,
                          bool adding, const std::string &key)
{
    if(adding)
    {
        if(key.empty()
            || key.find_first_of(" ,\t\r\n:") != std::string::npos)
        {
            client.queueMessage(":ircserv 696 " + client.getNickname()
                + " " + channel.getName() + " k * :Invalid channel key");
            return false;
        }

        if(channel.haskey() && channel.getKey() == key)
            return false;

        channel.setKey(key);
    }
    else
    {
        if(!channel.haskey())
            return false;

        if(key != channel.getKey())
        {
            client.queueMessage(":ircserv 475 " + client.getNickname()
                + " " + channel.getName() + " :Incorrect channel key");
            return false;
        }

        channel.removeKey();
    }

    return true;
}

static bool handleModeOperator(Client &client, Channel &channel,
                               bool adding, std::string &nickname)
{
    Server* server = client.getServer();
    Client* target = server->getClientByNickname(nickname);

    if(!target)
    {
        client.queueMessage(":ircserv 401 " + client.getNickname()
            + " " + nickname + " :No such nick/channel");
        return false;
    }

    if(!channel.isMember(target))
    {
        client.queueMessage(":ircserv 441 " + client.getNickname()
            + " " + nickname + " " + channel.getName()
            + " :They aren't on that channel");
        return false;
    }

    if(adding)
    {
        if(!channel.addOperator(target))
            return false;
    }
    else
    {
        if(!channel.removeOperator(target))
            return false;
    }

    nickname = target->getNickname();
    return true;
}

static bool handleModeLimit(Client &client, Channel &channel,
                            bool adding, std::string &value)
{
    if(!adding)
    {
        if(!channel.hasUserLimit())
            return false;

        channel.removeUserLimit();
        return true;
    }

    std::istringstream limitStream(value);
    std::size_t limit = 0;

    if(value.empty()
        || value.find_first_not_of("0123456789") != std::string::npos
        || !(limitStream >> limit)
        || limit == 0)
    {
        client.queueMessage(":ircserv 696 " + client.getNickname()
            + " " + channel.getName() + " l " + value
            + " :Invalid user limit");
        return false;
    }

    if(channel.hasUserLimit() && channel.getUserLimit() == limit)
        return false;

    channel.setUserLimit(limit);

    std::ostringstream oss;
    oss << limit;
    value = oss.str();

    return true;
}

static bool applyMode(Client &client, Channel &channel,
                      char mode, bool adding, std::string &modeArg)
{
    if(mode == 'i')
    {
        channel.setInviteOnly(adding);
        return true;
    }

    if(mode == 't')
    {
        channel.setTopicRestricted(adding);
        return true;
    }

    if(mode == 'k')
        return handleModeKey(client, channel, adding, modeArg);

    if(mode == 'o')
        return handleModeOperator(client, channel, adding, modeArg);

    if(mode == 'l')
        return handleModeLimit(client, channel, adding, modeArg);

    client.queueMessage(":ircserv 472 " + client.getNickname()
        + " " + mode + " :is unknown mode");

    return false;
}

static void notifyModeChange(Client &client, Channel &channel,
                             char mode, bool adding,
                             const std::string &modeArg)
{
    std::string prefix = ":" + client.getNickname()
        + "!" + client.getUsername()
        + "@" + client.getHostname();

    std::string modeMsg = prefix + " MODE "
        + channel.getName() + " ";

    if(adding)
        modeMsg += "+";
    else
        modeMsg += "-";

    modeMsg += mode;

    if(!modeArg.empty())
        modeMsg += " " + modeArg;

    modeMsg += "\r\n";

    client.getServer()->sendToChannel(channel.getName(), modeMsg, -1);
}

static void modifyChannelModes(Client &client, Channel &channel,
                               const std::vector<std::string> &cmds,
                               std::size_t i)
{
    std::string modeStr = cmds[i + 2];
    bool adding = true;
    std::size_t argIndex = i + 3;

    for(std::size_t j = 0; j < modeStr.size(); ++j)
    {
        char mode = modeStr[j];
        std::string modeArg;

        if(mode == '+')
        {
            adding = true;
            continue;
        }

        if(mode == '-')
        {
            adding = false;
            continue;
        }

        // Check if the mode requires an argument
        if(mode == 'k' || mode == 'o' || (mode == 'l' && adding))
        {
            if(argIndex >= cmds.size())
            {
                client.queueMessage(":ircserv 461 " + client.getNickname()
                    + " MODE :Not enough parameters");
                continue;
            }

            modeArg = cmds[argIndex];
            argIndex++;
        }

        if(applyMode(client, channel, mode, adding, modeArg))
            notifyModeChange(client, channel, mode, adding, modeArg);
    }
}

void cmdMode(Client &client, const std::vector<std::string> &cmds,
             size_t i)
{
    if(cmds.size() < i + 2)
    {
        client.queueMessage(":ircserv 461 " + client.getNickname()
            + " MODE :Not enough parameters");
        return;
    }

    std::string channelName = cmds[i + 1];
    Server* server = client.getServer();
    Channel* channel = server->getChannel(channelName);

    if(!channel)
    {
        client.queueMessage(":ircserv 403 " + client.getNickname()
            + " " + channelName + " :No such channel");
        return;
    }

    if(cmds.size() < i + 3)
    {
        displayChannelModes(client, *channel);
        return;
    }

    if(!checkModePermissions(client, *channel))
        return;

    modifyChannelModes(client, *channel, cmds, i);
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
