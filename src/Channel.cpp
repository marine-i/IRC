#include "Channel.hpp"
#include "Client.hpp"

Channel::Channel(): _inviteOnly(false){}

Channel::Channel(const std::string& name) : _name(name), _inviteOnly(false){}

Channel::~Channel(){}

const std::string& Channel::getName() const
{
	return _name;
}

bool Channel::isMember(Client* client) const
{
	if(!client)
		return false;
	return _members.find(client->getFd()) != _members.end();//verifier avec Diana comment elle appelle sont getter getFD
}

bool Channel::addMember(Client* client)
{
		if(!client || isMember(client))
			return false;

		bool firstMember = isEmpty(); //mémoriser état du channel avant d'ajouter le premier membre


		_members[client->getFd()] = client;

		if(firstMember)
			_operators[client->getFd()] = client;

		removeInvited(client);

		return true;
}
bool Channel::removeMember(Client * client)
{
	if(!isMember(client))
		return false;

	_members.erase(client->getFd());
	_operators.erase(client->getFd());

	return true;
}

bool Channel::isOperator(Client* client) const
{
	if(!client)
		return false;
	return _operators.find(client->getFd()) != _operators.end();
}

bool Channel::isEmpty() const
{
	return _members.empty();
}

bool Channel::addOperator(Client* client)
{
	if(!client || !isMember(client))
		return false;
	if(!isOperator(client))
		return false;
	_operators[client->getFd()] = client;
	return(true);
}
bool Channel::removeOperator(Client* client)
{
	if(!isOperator(client))
		return false;
	_operators.erase(client->getFd());
	return true;
}
const std::map<int, Client*>& Channel::getMembers() const
{
	return _members;
}

const std::string& Channel::getTopic() const
{
	return _topic;
}
void Channel::setTopic(const std::string& topic)
{
	_topic = topic;
}
bool Channel::addInvited(Client* client)
{
	if(!client || isMember(client))
		return false;
	if(isInvited(client))
		return false;

	_invited[client->getFd()] = client;
	return true;
}
bool Channel::removeInvited(Client* client)
{
	if(!isInvited(client))
		return false;
	_invited.erase(client->getFd());
	return true;
}
bool Channel::isInvited(Client* client) const
{
	if(!client)
		return false;
	return _invited.find(client->getFd()) != _invited.end();
}

//mode #general +i : true, mode #general -i false
bool Channel::isInviteOnly() const
{
	return _inviteOnly;
}
void Channel::setInviteOnly(bool inviteOnly)
{
	_inviteOnly = inviteOnly;
}




//bool Channel::haskey() const{}