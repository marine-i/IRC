#ifndef CHANNEL_HPP
# define CHANNEL_HPP

#include<map>
#include <string>

class Client;

class Channel{
public:
	Channel(); //voir avec Marine le type de map qu'elle utilise pour channel et si elle utilise un operator[] pour acceder au channels
	Channel(const std::string& name);
	//Channel(const std::string& name, std::string const &key); mode K
	~Channel();

	const std::string& getName() const; //get Channel Name 
	
	
	bool addMember(Client* client);
	bool removeMember(Client * client);
	bool isMember(Client* client) const;
	bool isOperator(Client* client) const;
	//bool haskey() const;
	bool isEmpty() const; //verifier si channel vide
	bool addOperator(Client* client);
	bool removeOperator(Client* client);
	const std::map<int, Client*>& getMembers() const;
	const std::string& getTopic() const;
	void setTopic(const std::string& topic);
	bool addInvited(Client* client);
	bool removeInvited(Client* client);
	bool isInvited(Client* client) const;
	bool isInviteOnly() const; //+i -i
	void setInviteOnly(bool inviteOnly);

private:
	std::string _name;
	std::string _topic;
	bool _inviteOnly;
	//std::string _key; //mode K
	std::map<int, Client*>_members; //use of std::map or std::set -> check avec Marine de comment elle stock les clients dans sa classe server
	std::map<int, Client*>_operators; //identier les user qui possède des droits admi dans le channel
	std::map<int, Client*>_invited;

};

#endif