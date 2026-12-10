#include "../includes/Client.hpp"

#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <algorithm>
#include <cctype>

// split command
std::vector<std::string> split_cmds(const std::string &av)
{
     std::vector<std::string> cmds;
    std::string ss(av);
    size_t i = 0;

    if (ss[0] == '\0')
    {
        cmds.pop_back();
        return (cmds);
    }
    while (i < ss.size())
    {
        size_t cut = ss.find(' ', i);
        if (cut == 0)
        {
            cmds.pop_back();
            return (cmds);
        }
        while (ss[i] == ' ')
            i++;
        if (cut != i)
            cut = i;
        cmds.push_back(ss);
        if (ss[i] == ':' && cmds.empty())
        {
            cmds.push_back(ss.substr(i + 1));
        }
        i++;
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
    if (exec_cmds(cmds[0]) == 1)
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
void    user_list()
{
    std::vector<std::string> user;

    // fd
    std::string user_fd = user[0];
    //hostname
    std::string user_host = user[1];
    // nickname
    std::string user_nick = user[2];
    // username
    std::string user_name = user[3];
    // realname
    std::string user_real = user[4];
    
}
void user_register()
{
    // verifier si la personne est bien inscrite et si on l'inscrit ou pas 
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
// recuperer ca et les stocker et ajouter une duree de vie 
// ne pas faire de buffer partager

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
// numeric replies
// socket et FD
// TCP est un flux non-bloquant et poll(), le serveur surveille tout le monde sans rester à attendre une seule personne.
// 1. Observer le protocole
// Relisez le sujet et choisissez votre client de référence. Observe ce qu'il envoie à la connexion, avec nc qui écoute à la place du serveur ou avec les logs bruts du client.

// 2. Concevoir la fiche Client
// Liste sur papier ce qu'il faut retenir : fd, hostname, nickname, username, realname, état d'inscription, données reçues en attente et données à envoyer. Chaque client a ses propres buffers.

// 3. Reconstituer les lignes
// Le buffer est une boîte aux lettres : tu accumules les morceaux et tu ne retires que les lignes complètes. Le reste attend la suite.

// Teste une ligne coupée, plusieurs lignes d'un coup et une ligne vide. Réfléchis aussi au cas d'une ligne trop longue. nc envoie souvent \n seul (nc -C envoie généralement \r\n), donc décidez si vous tolérez les deux.

// 4. Parser une ligne
// Le but est de la transformer en une commande et une liste de paramètres. Le parseur découpe, il n'exécute rien. Teste les espaces multiples, le : final, l'absence de paramètres et la casse de la commande.

// 5. Aiguiller les commandes (dispatch)
// C'est le standardiste : selon le nom de la commande, il appelle le bon traitement. Gère les commandes inconnues et celles envoyées avant la fin de l'inscription.

// 6. Inscrire le client

// PASS : le mot de passe, à envoyer avant de terminer l'inscription
// NICK : un pseudo valide et unique, sans tenir compte de la casse
// USER : le username et le realname
// Le message de bienvenue 001 (puis généralement 002 à 004) part une seule fois, quand toutes les conditions sont réunies.
// NICK et USER peuvent arriver dans un ordre différent.
// Ton client de référence enverra peut-être CAP en premier : vérifie qu'il ne reste pas bloqué.

// 7. Gérer la vie du client

// PING / PONG
// PRIVMSG vers un utilisateur, puis vers un channel avec ta mate
// QUIT et les déconnexions brutales : le client doit disparaître partout, y compris des channels, des listes d'opérateurs et des invitations.
// Un changement de pseudo après l'inscription doit être annoncé aux personnes concernées.

// 8. Tester l'ensemble
// Teste avec plusieurs clients à la fois. Avec nc, utilise Ctrl+D pour envoyer une commande en plusieurs morceaux. Coupe aussi une connexion au milieu d'une commande, puis lance Valgrind.





