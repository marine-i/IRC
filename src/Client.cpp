#include "../includes/Client.hpp"

// split command
std::vector<std::string> split_cmds(const std::string &av)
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
        // if (i == 512)
        // {
        //         cmds.pop_back();
        // }
        
    }
    
    return cmds;
}

// return the place of the command
int exec_cmds(std::string main_cmd)
{
    std::transform(main_cmd.begin(), main_cmd.end(), main_cmd.begin(), ::toupper);
    std::string cmds_check[] = {"PRIVMSG" , "JOIN" , "PART", "QUIT" , "KICK", "INVITE", "TOPIC", "MODE"};
    int j = -1;

    for(int i=0; i < 8; i++)
    {
        if(strcmp(main_cmd.c_str(),cmds_check[i].c_str()) == 0)
           {
                j = i;
                return j;
           }
    }
    return j;
}

// class command and tell if the line start with a command or a prefix
int add_cmds(std::vector<std::string> cmds)
{
    // prefix
    if (exec_cmds(cmds[0]) == -1)
    {
        std::string first_cmd = cmds[0];
        std::cout<<first_cmd;
        //CMD
        std::string main_cmd = cmds[1];
        std::cout<<main_cmd;
        // param
        std::string params = cmds[2];
        std::cout<<params;
        // last param
        std::string last_params = cmds[3];
        std::cout<<last_params;
        // space?
        return (1);
    }
    else 
    {
        //CMD
        std::string main_cmd = cmds[0];
        std::cout<<main_cmd;
        // param
        std::string params = cmds[1];
        std::cout<<params;
        // last param
        std::string last_params = cmds[2];
        std::cout<<last_params;
        return(0);
    }
    
}

// stock user information
// void    user_list(std::vector<std::string> user)
// {
//     struct client client;

//     // fd
//     client.user_fd = user[0];
//     //hostname
//     client.user_host = user[1];
//     // nickname
//     client.user_nick = user[2];
//     // username
//     client.user_name = user[3];
//     // realname
//     client.user_real = user[4];
// }

void user_register()
{
    // verify if the user is register or not and if not if tjey can be add on the channel
}
void quit_cmd()
{
    // quit 
}
void privmsg()
{
    // private message 
}

void join()
{
    // join channel
}
void part()
{

}

void kick()
{

}
void invite()
{

}

void mode()
{

}
void topic()
{

}

void error()
{

}

void    user_cmd(std::vector<std::string> cmds, size_t i)
{
    size_t nb = exec_cmds(cmds[i]);
    if ( nb == 0)
        privmsg();
    else if (nb == 1)
        join();
    else if (nb == 2)
        part();
    else if (nb == 3)
        quit_cmd();
    else if (nb == 4)
        kick();
    else if (nb == 5)
        invite();
    else if (nb == 6)
        topic();
    else if (nb == 7)
        mode();
    else
        error();
}

void main_user(char **av)
{
    std::vector<std::string> cmds;
    int i = 0;
    cmds = split_cmds(*av);
    i = add_cmds(cmds);
    user_cmd(cmds, i);
}
