#include "Channel.hpp"
#include "Client.hpp"

Channel::Channel(): _inviteOnly(false), _topicRestricted(false), _userLimit(0){}

Channel::Channel(const std::string& name) : _name(name), _inviteOnly(false), _topicRestricted(false), _userLimit(0){}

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
	if(isOperator(client))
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

//mode #general +t : true, mode #general -t false
//only generator can change the topic

bool Channel::isTopicRestricted() const
{
	return _topicRestricted;
}

void Channel::setTopicRestricted(bool topicRestricted)
{
	_topicRestricted = topicRestricted;
}

//mode #general +k : true, mode #general -k false
//password require to join the channel
const std::string& Channel::getKey() const
{
	return _key;
}

bool Channel::haskey() const
{
	if(_key.empty())
		return false;
	else
		return true;
}

void Channel::setKey(const std::string& key)
{
	_key = key;
}

void Channel::removeKey()
{
	_key.clear();
}

//mode #general +l : true, mode #general -l false
//number of user is limited to join the channel(or not)
std::size_t Channel::getUserLimit() const
{
	return _userLimit;
}

void Channel::setUserLimit(std::size_t limit)
{
	_userLimit = limit;
}

void Channel::removeUserLimit()
{
	_userLimit = 0;
}

bool Channel::hasUserLimit() const
{
	if(!_userLimit)
		return false;
	else
		return true;
}

bool Channel::isFull() const
{
	if(!hasUserLimit())
		return false;
	if( _members.size() >= _userLimit)
		return true;
	else
		return false;
}
