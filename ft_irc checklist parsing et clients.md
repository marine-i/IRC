# ft\_irc : checklist parsing et clients

## 0. Se mettre d'accord à trois

- [ ] Décider qui crée, possède et détruit les clients et les channels
- [ ] Définir comment les données reçues arrivent au parsing
- [ ] Définir comment une réponse est mise en attente d'envoi
- [ ] Définir comment une commande accède à un channel
- [ ] Attribuer chaque commande à une personne, dont PRIVMSG, JOIN, PART, QUIT, KICK, INVITE, TOPIC et MODE

**Pièges potentiels :** deux personnes codent la même commande, ou personne ne sait qui nettoie un client supprimé.

## 1. Observer le protocole

- [ ] Relire le sujet et choisir le client de référence
- [ ] Observer ce que ce client envoie à la connexion
- [ ] Comprendre la forme `[:préfixe] COMMANDE [paramètres] [:dernier paramètre]`

**Pièges potentiels :** vouloir coder un client IRC, alors que ta partie est la gestion des clients côté serveur. Le client peut aussi envoyer `CAP` en premier.

## 2. Concevoir la fiche Client

- [ ] Lister les informations d'identité : fd, hostname, nickname, username, realname
- [ ] Définir l'état d'inscription
- [ ] Prévoir pour chaque client les données reçues et les données à envoyer
- [ ] Définir la durée de vie d'un client

**Pièges potentiels :** un buffer partagé entre clients, ou un pointeur ou itérateur utilisé après une suppression.

## 3. Reconstituer les lignes

- [ ] Accumuler les morceaux reçus
- [ ] Extraire uniquement les lignes complètes et garder le reste
- [ ] Décider si `\n` seul est toléré en plus de `\r\n`
- [ ] Définir le traitement des lignes de plus de 512 caractères, fin de ligne comprise
- [ ] Tester une ligne coupée, plusieurs lignes d'un coup et une ligne vide

**Pièges potentiels :** croire qu'un `recv` donne exactement une commande.

## 4. Parser une ligne

- [ ] Isoler la commande
- [ ] Découper les paramètres
- [ ] Garder le dernier paramètre après `:` en un seul morceau
- [ ] Tester les espaces multiples, l'absence de paramètres et la casse de la commande

**Pièges potentiels :** couper un message à chaque espace, ou exécuter la commande dans le parseur.

## 5. Aiguiller les commandes

- [ ] Relier chaque commande à son traitement
- [ ] Gérer les commandes inconnues (421)
- [ ] Bloquer les commandes non autorisées avant l'inscription (451)
- [ ] Vérifier les paramètres obligatoires (erreur selon la commande, souvent 461)

**Pièges potentiels :** bloquer aussi les commandes nécessaires à l'inscription.

## 6. Inscrire le client

- [ ] Gérer PASS (464 si mot de passe incorrect, 462 si déjà inscrit)
- [ ] Gérer NICK : absent (431), invalide (432), déjà pris (433)
- [ ] Gérer USER et le realname
- [ ] Accepter NICK et USER dans les deux ordres
- [ ] Envoyer 001, puis généralement 002 à 004, une seule fois
- [ ] Vérifier que le client de référence ne reste pas bloqué sur CAP

**Pièges potentiels :** valider l'inscription sans le bon mot de passe, ou comparer les pseudos en tenant compte de la casse.

## 7. Gérer la vie du client

- [ ] Gérer PING et PONG
- [ ] Gérer PRIVMSG vers un utilisateur (401, 411, 412)
- [ ] Gérer PRIVMSG vers un channel avec ta mate
- [ ] Annoncer les changements de pseudo aux personnes concernées
- [ ] Gérer QUIT et les déconnexions brutales
- [ ] Retirer le client des channels, des listes d'opérateurs et des invitations

**Pièges potentiels :** laisser quelque part une référence vers un client supprimé.

## 8. Tester l'ensemble

- [ ] Tester plusieurs clients en même temps
- [ ] Envoyer une commande en morceaux avec `nc` et `Ctrl+D`
- [ ] Couper une connexion au milieu d'une commande
- [ ] Tester le parcours complet avec le client de référence
- [ ] Lancer Valgrind

**Pièges potentiels :** tester uniquement des commandes bien écrites avec un seul client.

## Références

[RFC 2812](https://www.rfc-editor.org/rfc/rfc2812) et [Modern IRC](https://modern.ircdocs.horse/). Le sujet de ton campus reste la référence pour les exigences.
