#ifndef CHANNNEL_HPP
# define CHANNEL_HPP

#include<map>
#include <string>
#include <cstddef>

class Client;

class Channel{
public:
	Channel();
	Channel(const std::string& name);
	~Channel();

	const std::string& getName() const; //get Channel Name 
	
	
	bool addMember(Client* client);
	bool removeMember(Client * client);
	bool isMember(Client* client) const;
	bool isOperator(Client* client) const; //+o -o
	bool isEmpty() const; //verifier si channel vide
	bool addOperator(Client* client); //+o -o
	bool removeOperator(Client* client);
	const std::map<int, Client*>& getMembers() const;
	const std::string& getTopic() const;
	void setTopic(const std::string& topic);
	bool addInvited(Client* client);
	bool removeInvited(Client* client);
	bool isInvited(Client* client) const;

	bool isInviteOnly() const; //+i -i
	void setInviteOnly(bool inviteOnly);

	bool isTopicRestricted() const; // +t -t
	void setTopicRestricted(bool topicRestricted);
	
	const std::string& getKey() const; // +k -k
	bool haskey() const;
	void setKey(const std::string& key);
	void removeKey();

	std::size_t getUserLimit() const; // +l -l
	void setUserLimit(std::size_t limit);
	void removeUserLimit();
	bool hasUserLimit() const;
	bool isFull() const;

private:
	std::string _name;
	std::string _topic; 
	bool _inviteOnly; //mode i
	bool _topicRestricted; //mode t
	std::string _key; //mode k
	std::size_t _userLimit; //mode l

	std::map<int, Client*>_members; //use of std::map or std::set -> check avec Marine de comment elle stock les clients dans sa classe server
	std::map<int, Client*>_operators; //identier les user qui possède des droits admi dans le channel
	std::map<int, Client*>_invited;

};

#endif


