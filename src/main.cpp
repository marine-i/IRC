#include <../includes/Server.hpp>
#include <../includes/Client.hpp>
#include <iostream>
#include <sstream>
#include <exception>
#include <csignal>

int	parsePort(std::string portValue)
{
	int	port;

	if (portValue.empty())
		throw std::runtime_error("Error : Empty port");
	
	std::size_t found = portValue.find('+');
	if (found != std::string::npos)
		throw std::runtime_error("Error : Invalid port");

	std::stringstream ss(portValue);
	if (!(ss >> port) || !ss.eof() || port <= 0 || port > 65535)
		throw std::runtime_error("Error : Invalid port");

	return (port);
}

void	checkPassword(std::string passwordValue)
{
	if (passwordValue.empty())
		throw std::runtime_error("Error : Empty password");
	
	if (passwordValue.length() >= 100)
		throw std::runtime_error("Error : Password too long");
	
	std::string whitespaces(" \t\f\v\n\r");
	if (passwordValue.find_first_of(whitespaces) != std::string::npos)
		throw std::runtime_error("Error : Invalid password");
}

int main(int ac, char **av)
{
	try
	{
		if (ac != 3)
		{
			std::cerr << "Error : ./ircserv port password" << std::endl;
			return 1;
		}

		int port = parsePort(av[1]);

		std::string	password(av[2]);
		checkPassword(password);
	
		Server server(port, password);
		server.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
		return 1;
	}
	return 0;
}

// static int                      g_failed = 0;
// static std::map<int, Client>    g_clients;      // les clients du "serveur"
// static const char               *PASSWORD = "secret";

// // Affiche \r et \n de facon lisible
// static std::string esc(const std::string &s)
// {
//     std::string out;

//     for (size_t k = 0; k < s.size(); k++)
//     {
//         if (s[k] == '\r')
//             out += "\\r";
//         else if (s[k] == '\n')
//             out += "\\n";
//         else
//             out += s[k];
//     }
//     return out;
// }

// static void check(const std::string &got, const std::string &expected, const std::string &name)
// {
//     bool ok = (got == expected);

//     std::cout << (ok ? "[OK] " : "[KO] ") << name << std::endl;
//     if (!ok)
//     {
//         std::cout << "      attendu : " << esc(expected) << std::endl;
//         std::cout << "      obtenu  : " << esc(got) << std::endl;
//         g_failed++;
//     }
// }

// static void checkTrue(bool cond, const std::string &name)
// {
//     std::cout << (cond ? "[OK] " : "[KO] ") << name << std::endl;
//     if (!cond)
//         g_failed++;
// }

// static bool has(const std::string &s, const std::string &part)
// {
//     return (s.find(part) != std::string::npos);
// }

// // Cree un client (fd, hostname "host") dans le "serveur"
// static Client &newClient(int fd)
// {
//     g_clients[fd] = Client(fd);
//     g_clients[fd].setHostname("host");
//     return g_clients[fd];
// }

// // Le client envoie une ligne ; on renvoie ce que le serveur lui a repondu
// static std::string say(Client &c, const std::string &line)
// {
//     c.clearOctet(c.getSendBuffer().size());     // on repart d'un buffer vide
//     mainUser(c, line, PASSWORD, g_clients);
//     return c.getSendBuffer();
// }

// // Un client deja inscrit (pseudo = nick, username "u")
// static Client &registered(int fd, const std::string &nick)
// {
//     Client &c = newClient(fd);

//     say(c, "PASS secret");
//     say(c, "NICK " + nick);
//     say(c, "USER u 0 * :Real Name");
//     return c;
// }

// int client_test()
// {
//     std::cout << "=== Inscription : PASS, NICK, USER ===" << std::endl;
//     {
//         g_clients.clear();
//         Client &a = newClient(1);
//         check(say(a, "PASS secret"), "", "PASS correct : aucune reponse");
//         check(say(a, "NICK diana"), "", "NICK : pas de bienvenue tant qu'il manque USER");
//         std::string r = say(a, "USER d 0 * :Diana Dupont");
//         checkTrue(r.find(":ircserv 001 diana :Welcome to the Internet Relay Network diana!d@host\r\n") == 0,
//                   "001 envoye des que PASS + NICK + USER sont la");
//         checkTrue(has(r, " 002 diana ") && has(r, " 003 diana ") && has(r, " 004 diana "), "002, 003 et 004 suivent");
//         checkTrue(a.isRegistered(), "le client est inscrit");
//         checkTrue(a.getRealname() == "Diana Dupont", "le realname garde ses espaces");
//     }
//     {
//         g_clients.clear();
//         Client &b = newClient(1);
//         check(say(b, "USER d 0 * :Diana"), "", "USER en premier : rien");
//         check(say(b, "NICK diana"), "", "NICK : rien (il manque PASS)");
//         checkTrue(has(say(b, "PASS secret"), " 001 diana "), "autre ordre : 001 arrive avec le dernier element");
//     }
//     {
//         g_clients.clear();
//         Client &a = registered(1, "diana");
//         checkTrue(!has(say(a, "NICK bob"), " 001 "), "pas de 2e bienvenue apres un changement de pseudo");
//         a.setNickname("diana");
//         check(say(a, "NICK bob"), ":diana!u@host NICK :bob\r\n", "changement de pseudo : le client en est informe");
//     }

//     std::cout << "\n=== Mot de passe ===" << std::endl;
//     {
//         g_clients.clear();
//         Client &c = newClient(1);
//         check(say(c, "PASS nope"), ":ircserv 464 * :Password incorrect\r\n", "mauvais mot de passe : 464");
//         check(say(c, "NICK n1"), "", "NICK accepte");
//         check(say(c, "USER u 0 * :R"), "", "USER accepte, mais pas de bienvenue");
//         checkTrue(!c.isRegistered(), "pas inscrit sans le bon mot de passe");
//         check(say(c, "PASS"), ":ircserv 461 n1 PASS :Not enough parameters\r\n", "PASS sans parametre : 461");
//         checkTrue(has(say(c, "PASS secret"), " 001 n1 "), "le bon mot de passe arrive ensuite : 001");
//     }

//     std::cout << "\n=== NICK ===" << std::endl;
//     {
//         g_clients.clear();
//         Client &c = newClient(1);
//         check(say(c, "NICK"), ":ircserv 431 * :No nickname given\r\n", "NICK sans parametre : 431");
//         check(say(c, "NICK 1abc"), ":ircserv 432 * 1abc :Erroneus nickname\r\n", "commence par un chiffre : 432");
//         check(say(c, "NICK #x"), ":ircserv 432 * #x :Erroneus nickname\r\n", "caractere interdit : 432");
//         std::string longNick(31, 'a');
//         check(say(c, "NICK " + longNick), ":ircserv 432 * " + longNick + " :Erroneus nickname\r\n", "31 caracteres : 432");
//         check(say(c, "NICK " + std::string(30, 'a')), "", "30 caracteres : accepte");
//         check(say(c, "NICK a-b_c[1]"), "", "tiret, underscore, crochets et chiffre : accepte");
//     }
//     {
//         g_clients.clear();
//         Client &a = registered(1, "diana");
//         Client &b = newClient(2);
//         check(say(b, "NICK Diana"), ":ircserv 433 * Diana :Nickname is already in use\r\n", "pseudo deja pris (casse ignoree) : 433");
//         check(say(b, "NICK diana2"), "", "un autre pseudo : accepte");
//         checkTrue(!has(say(a, "NICK diana"), " 433 "), "reprendre son propre pseudo n'est pas une erreur");
//     }

//     std::cout << "\n=== USER ===" << std::endl;
//     {
//         g_clients.clear();
//         Client &c = newClient(1);
//         check(say(c, "USER d 0 *"), ":ircserv 461 * USER :Not enough parameters\r\n", "USER avec 3 parametres : 461");
//         Client &d = registered(2, "diana");
//         check(say(d, "PASS secret"), ":ircserv 462 diana :You may not reregister\r\n", "PASS apres l'inscription : 462");
//         check(say(d, "USER x 0 * :y"), ":ircserv 462 diana :You may not reregister\r\n", "USER apres l'inscription : 462");
//     }

//     std::cout << "\n=== Commandes et inscription ===" << std::endl;
//     {
//         g_clients.clear();
//         Client &c = newClient(1);
//         check(say(c, "FOO bar"), ":ircserv 421 * FOO :Unknown command\r\n", "commande inconnue : 421");
//         check(say(c, "PRIVMSG bob :hi"), ":ircserv 451 * :You have not registered\r\n", "PRIVMSG avant l'inscription : 451");
//         check(say(c, "JOIN #x"), ":ircserv 451 * :You have not registered\r\n", "JOIN avant l'inscription : 451");
//         check(say(c, "QUIT"), "", "QUIT est permis avant l'inscription");
//         Client &d = registered(2, "diana");
//         check(say(d, "FOO bar"), ":ircserv 421 diana FOO :Unknown command\r\n", "inconnue apres l'inscription : 421 avec le pseudo");
//         check(say(d, "PRIVMSG bob :hi"), "", "PRIVMSG inscrit : aucune erreur (la commande reste a ecrire)");
//     }

//     std::cout << "\n=== Lignes bizarres ===" << std::endl;
//     {
//         g_clients.clear();
//         Client &c = newClient(1);
//         check(say(c, ""), "", "ligne vide : ignoree");
//         check(say(c, "     "), "", "que des espaces : ignoree");
//         check(say(c, ":abc"), "", "un prefixe sans commande : ignore");
//         say(c, ":srv pass secret");
//         say(c, "nick bob");
//         checkTrue(has(say(c, "user u 0 * :R"), " 001 bob "), "minuscules et prefixe accepte");
//     }

//     std::cout << "\n=== PING, PONG, CAP ===" << std::endl;
//     {
//         g_clients.clear();
//         Client &c = newClient(1);
//         check(say(c, "PING abc"), ":ircserv PONG ircserv :abc\r\n", "PING : PONG avec le meme jeton");
//         check(say(c, "PING"), ":ircserv 409 * :No origin specified\r\n", "PING sans parametre : 409");
//         check(say(c, "PONG abc"), "", "PONG : ignore");
//         check(say(c, "CAP LS"), "", "CAP : ignore");
//     }

//     std::cout << std::endl;
//     if (g_failed == 0)
//         std::cout << "Tous les tests passent." << std::endl;
//     else
//         std::cout << g_failed << " test(s) KO." << std::endl;
//     return (g_failed == 0 ? 0 : 1);
// }
// static int bad=0;
// static void ck(bool b,const char*s){std::cout<<(b?"[OK] ":"[KO] ")<<s<<"\n"; if(!b)bad++;}
// static bool has(Client&c,const std::string&s){return c.getSendBuffer().find(s)!=std::string::npos;}
// static void reg(Client&c,const char*n,std::map<int,Client>&m){
//  mainUser(c,"PASS pw",  "pw",m); mainUser(c,std::string("NICK ")+n,"pw",m); mainUser(c,"USER u 0 * :Real","pw",m); c.clearOctet(100000);}


// int	parsePort(std::string portValue)
// {
// 	int	port;

// 	if (portValue.empty())
// 		throw std::runtime_error("Error : Empty port");
	
// 	std::size_t found = portValue.find('+');
// 	if (found != std::string::npos)
// 		throw std::runtime_error("Error : Invalid port");

// 	std::stringstream ss(portValue);
// 	if (!(ss >> port) || !ss.eof() || port <= 0 || port > 65535)
// 		throw std::runtime_error("Error : Invalid port");

// 	return (port);
// }

// void	checkPassword(std::string passwordValue)
// {
// 	if (passwordValue.empty())
// 		throw std::runtime_error("Error : Empty password");
	
// 	if (passwordValue.length() >= 100)
// 		throw std::runtime_error("Error : Password too long");
	
// 	std::string whitespaces(" \t\f\v\n\r");
// 	if (passwordValue.find_first_of(whitespaces) != std::string::npos)
// 		throw std::runtime_error("Error : Invalid password");
// }
// // Passe 0 a 1 quand les mots simples marchent et que tu geres le ':'
// #ifndef TEST_COLON
// # define TEST_COLON 0
// #endif

// struct TestCase
// {
//     const char *line;       // la ligne envoyee au parseur
//     const char *expected;   // le resultat attendu : chaque mot entre crochets
// };

// // Etape A : mots simples (sans ':')
// static const TestCase simple[] = {
//     { "PING",               "[PING]" },
//     { "nick diana",         "[nick][diana]" },
//     { "JOIN #42",           "[JOIN][#42]" },
//     { "  PING",             "[PING]" },
//     { "a    b",             "[a][b]" },
//     { "USER  d  0 *   x",   "[USER][d][0][*][x]" }
// };

// // Etape A+ : cas limites
// static const TestCase edge[] = {
//     { "",                   "" },
//     { "     ",              "" },
//     { "PING  ",             "[PING]" },
//     { "  a  b  ",           "[a][b]" }
// };

// // Etape B : le ':'
// static const TestCase colon[] = {
//     { "PRIVMSG bob :salut ça va",       "[PRIVMSG][bob][salut ça va]" },
//     { ":diana!d@host JOIN #42",         "[:diana!d@host][JOIN][#42]" },
//     { "PRIVMSG bob :",                  "[PRIVMSG][bob][]" },
//     { "PRIVMSG bob ::)",                "[PRIVMSG][bob][:)]" },
//     { "USER  d  0 *   :Diana Dupont",   "[USER][d][0][*][Diana Dupont]" },
//     { "PRIVMSG bob hello world",        "[PRIVMSG][bob][hello][world]" }
// };

// // Etape C : cas pieges (ce que les etapes A, A+ et B ne couvrent pas)
// static const TestCase tricky[] = {
//     { "PING ",                                  "[PING]" },
//     { " ",                                      "" },
//     { "a  b ",                                  "[a][b]" },
//     { ":diana!d@host PRIVMSG bob :salut ça va", "[:diana!d@host][PRIVMSG][bob][salut ça va]" },
//     { "PRIVMSG bob :salut :) ça va",            "[PRIVMSG][bob][salut :) ça va]" },
//     { "a b:c",                                  "[a][b:c]" }
// };

// // Affiche un vecteur : chaque mot entre crochets
// static std::string show(const std::vector<std::string> &v)
// {
//     std::string out;
//     for (size_t i = 0; i < v.size(); i++)
//         out += "[" + v[i] + "]";
//     return out;
// }

// // Lance une serie de tests, renvoie le nombre de tests rates
// static int run_section(const char *title, const TestCase *tests, size_t n)
// {
//     int failed = 0;

//     std::cout << "\n=== " << title << " ===" << std::endl;
//     for (size_t i = 0; i < n; i++)
//     {
//         std::string got;
//         try
//         {
//             got = show(splitCmds(tests[i].line));
//         }
//         catch (const std::exception &e)
//         {
//             got = std::string("EXCEPTION : ") + e.what();
//         }
//         bool ok = (got == tests[i].expected);
//         if (!ok)
//             failed++;
//         std::cout << (ok ? "[OK] " : "[KO] ") << "\"" << tests[i].line << "\"" << std::endl;
//         if (!ok)
//         {
//             std::cout << "      attendu : " << tests[i].expected << std::endl;
//             std::cout << "      obtenu  : " << got << std::endl;
//         }
//     }
//     return failed;
// }
 
// int main(int ac, char **av)
// {
//     (void) ac;
//     (void) av;
    
//     int failed = 0;
//     failed += run_section("Etape A : mots simples", simple, sizeof(simple) / sizeof(simple[0]));
//     failed += run_section("Etape A+ : cas limites", edge, sizeof(edge) / sizeof(edge[0]));
//     if (TEST_COLON)
//         failed += run_section("Etape B : le ':'", colon, sizeof(colon) / sizeof(colon[0]));
//     failed += run_section("Etape C : cas pieges", tricky, sizeof(tricky) / sizeof(tricky[0]));

//     std::cout << std::endl;
//     if (failed == 0)
//         std::cout << "Tous les tests passent." << std::endl;
//     else
//         std::cout << failed << " test(s) KO." << std::endl;
//     client_test();
//     return (failed == 0 ? 0 : 1);
//     std::map<int,Client> m; m[4]=Client(4); m[5]=Client(5);
//  Client&a=m[4]; Client&b=m[5]; reg(a,"alice",m); reg(b,"bob",m);
//  mainUser(a,"PRIVMSG bob :salut tout le monde","pw",m);
//  ck(has(b,":alice!u@hostname PRIVMSG bob :salut tout le monde\r\n"),"PRIVMSG livre a bob");
//  ck(!a.hasPendingData(),"alice ne recoit rien");
//  mainUser(a,"PRIVMSG BOB :casse","pw",m); ck(has(b,"casse"),"casse ignoree");
//  mainUser(a,"PRIVMSG zzz :x","pw",m); ck(has(a," 401 alice zzz :No such nick/channel"),"401");a.clearOctet(9999);
//  mainUser(a,"PRIVMSG","pw",m); ck(has(a," 411 "),"411");a.clearOctet(9999);
//  mainUser(a,"PRIVMSG bob","pw",m); ck(has(a," 412 "),"412");a.clearOctet(9999);
//  mainUser(a,"PRIVMSG #chan :hi","pw",m); ck(!a.hasPendingData(),"#chan laisse au mate");
//  mainUser(a,"PRIVMSG bob,zzz :deux","pw",m); ck(has(b,"deux")&&has(a,"401"),"plusieurs cibles");
//  ck(!a.wantsQuit(),"pas quit"); mainUser(a,"QUIT :bye","pw",m);
//  ck(a.wantsQuit()&&has(a,"ERROR :Closing Link: hostname (bye)"),"QUIT");
//  Client c(9); mainUser(c,"QUIT","pw",m); ck(c.wantsQuit()&&has(c,"(Client Quit)"),"QUIT avant inscription");
//  return bad;
// 	// try
// 	// {
// 	// 	if (ac != 3)
// 	// 	{
// 	// 		std::cerr << "Error : ./ircserv port password" << std::endl;
// 	// 		return 1;
// 	// 	}

// 	// 	int port = parsePort(av[1]);

// 	// 	std::string	password(av[2]);
// 	// 	checkPassword(password);
	
// 	// 	Server server(port, password);
// 	// 	server.run();
// 	// }
// 	// catch(const std::exception& e)
// 	// {
// 	// 	std::cerr << e.what() << '\n';
// 	// 	return 1;
// 	// }
// 	return 0;
// }