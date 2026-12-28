*This project has been created as part of the 42 curriculum by mariefra, maiguna, dimohame.*

# ft_irc

`ft_irc` is a lightweight IRC server written in C++98. It accepts multiple TCP clients, handles IRC registration, lets users exchange private messages, and provides channel management with operator permissions.

## Description

The goal of this project is to understand how a text-based network protocol works by implementing an IRC server from scratch. The server follows the client-server model: IRC clients connect to it, authenticate, choose a nickname and username, then communicate privately or through channels.

The implementation is single-process and event-driven. All sockets are non-blocking and one `poll()` loop monitors the listening socket as well as connected clients for incoming and outgoing data.

Main features include:

- Multiple simultaneous TCP clients on IPv4.
- Password-based authentication and IRC client registration.
- Non-blocking socket I/O managed by `poll()`.
- Per-client receive and send buffers.
- Reconstruction of commands received across multiple packets.
- Private messages between users and messages broadcast to channel members.
- Channel creation, membership, invitations, topics and operator controls.
- IRC numeric replies for common success and error cases.
- Graceful client cleanup on `QUIT` or disconnection.

## Supported commands

| Command | Purpose |
| --- | --- |
| `PASS` | Authenticate with the server password. |
| `NICK` | Set or change a nickname. |
| `USER` | Set the username and real name. |
| `PING` | Check the connection and receive a `PONG` reply. |
| `QUIT` | Leave the server. |
| `JOIN` | Create or join a channel. |
| `PRIVMSG` | Send a message to a user or a channel. |
| `KICK` | Let a channel operator remove a member from the channel with an optional reason. |
| `INVITE` | Invite a user to a channel. |
| `TOPIC` | View or change a channel topic. |
| `MODE` | View or update channel modes. |

### Channel modes

| Mode | Purpose |
| --- | --- |
| `i` | Enable or disable invite-only access. |
| `t` | Restrict topic changes to channel operators. |
| `k` | Set or remove a channel key. |
| `o` | Grant or remove channel operator privileges. |
| `l` | Set or remove the channel user limit. |

The first user to join a newly created channel automatically becomes its operator.

## Architecture

```text
.
├── includes/
│   ├── Channel.hpp
│   ├── Client.hpp
│   └── Server.hpp
├── src/
│   ├── Channel.cpp
│   ├── Client.cpp
│   ├── Commands.cpp
│   ├── Server.cpp
│   └── main.cpp
├── Makefile
└── README.md
```

- `Server` owns the listening socket, connected clients, channels and `poll()` event loop.
- `Client` stores registration data and the buffers used to receive and queue IRC messages.
- `Channel` manages members, operators, invited users, topics and channel modes.
- `Commands.cpp` contains channel-specific command handlers.

## Instructions

### Requirements

- A Unix-like operating system.
- A C++ compiler supporting C++98.
- `make`.
- An IRC client or `nc` for manual testing.

### Compilation

Build the server from the repository root:

```sh
make
```

The Makefile also provides the following rules:

```sh
make clean   # Remove object files
make fclean  # Remove object files and the executable
make re      # Rebuild the project from scratch
```

### Execution

Start the server with a port and a connection password:

```sh
./ircserv <port> <password>
```

Example:

```sh
./ircserv 6667 secret
```

The current implementation listens on `127.0.0.1`, so clients must connect from the same machine.

### Connect with `nc`

Open a second terminal and connect to the running server:

```sh
nc 127.0.0.1 6667
```

Register a client and join a channel:

```irc
PASS secret
NICK Marine
USER marine 0 * :Marine Example
JOIN #general
PRIVMSG #general :Hello from Marine!
```

Open another terminal, repeat the connection and registration steps with a different nickname, then join `#general` to test channel messaging between clients.

## Tests

Start with a fresh `#general` channel. Follow the [connection steps](#connect-with-nc) as Marine, then open another terminal and connect as Marie. Keep both clients connected. Marine is the operator because she joined first.

```irc
PASS secret
NICK Marie
USER marie 0 * :Marie Example
JOIN #general
```

### Test the channel topic

As Marine, set the topic to `TEST`. Both clients should receive the topic change.

```irc
TOPIC #general :TEST
```

As Marie, send `TOPIC #general` to read the topic. The server should reply with `332 Marie #general :TEST`.

### Test KICK

As Marie, send `KICK #general Marine`. The server should return `482` because Marie is a regular member. Both users stay in the channel.

As Marine, remove Marie from `#general`.

```irc
KICK #general Marie :Test removal
```

Both clients should receive the `KICK` message, including the reason. If you omit the reason, the server uses the operator's nickname.

Marie stays connected to the server. From her terminal, send `TOPIC #general` to confirm that the server returns `442` because she is outside the channel. Then send `JOIN #general` to rejoin before testing the modes.

### Test individual modes

Run `MODE #general` from both terminals. On a fresh channel, the server replies with `324 Marie #general +` for Marie and `324 Marine #general +o` for Marine. The `o` reflects Marine's operator status.

Run the following commands in order as Marine. To check the join restrictions, register a third client as Diana and keep her outside the channel until the combined test.

| Command | Expected result |
| --- | --- |
| `MODE #general +i` | Diana's `JOIN #general` returns `473` without an invitation. |
| `MODE #general -i` | Users can join without an invitation. |
| `MODE #general +t` | Only operators can change the topic. Marie's `TOPIC #general :Updated` returns `482`. |
| `MODE #general -t` | Any member can change the topic. Marie can repeat the same command successfully. |
| `MODE #general +o Marie` | Marie becomes an operator. Her `MODE #general` query now shows `+o`. |
| `MODE #general -o Marie` | Marie becomes a regular member again. |
| `MODE #general +l 2` | Both places are taken. Diana's `JOIN #general` returns `471`. |
| `MODE #general +l -2` | The server rejects the negative limit with `696`. The limit stays at 2. |
| `MODE #general +l abc` | The server rejects the non-numeric limit with `696`. The limit stays at 2. |
| `MODE #general -l` | The server removes the user limit. |

### Test combined modes

As Marine, enable all five modes in one command.

```irc
MODE #general +itkol pass Marie 10
```

The channel now requires an invitation and the key `pass`. Only operators can change the topic. Marie becomes an operator and the channel can hold up to 10 users.

1. As Diana, send `JOIN #general pass`. The server returns `473` because Diana still needs an invitation.
2. As Marine, send `INVITE Diana #general`.
3. As Diana, send `JOIN #general` to check for error `475`, then send `JOIN #general pass` to join successfully.

As Marine, undo the changes using the current key and Marie's nickname.

```irc
MODE #general -itkol pass Marie
```

Run `MODE #general` again. Marie should see `+` and Marine should still see `+o`.

### Test fragmented input

IRC commands may arrive across several TCP packets. With `nc`, type part of a command and press `Ctrl-D` to send it without closing the connection, then send the remaining fragments. The server buffers the data and executes the command only after receiving a complete line.

## Technical choices

- C++98 with `-Wall -Wextra -Werror`.
- IPv4 TCP sockets.
- One non-blocking event loop based on `poll()`.
- `std::map` containers for clients and channels.
- Separate receive and send buffers for each client.
- `POLLIN` for incoming data and on-demand `POLLOUT` for queued responses.
- Case-insensitive command and nickname lookup.

## Resources

### References

- [ft_irc subject](./IRC_en.subject.pdf)
- [RFC 1459 - Internet Relay Chat Protocol](https://datatracker.ietf.org/doc/html/rfc1459/)
- [RFC 2812 - Internet Relay Chat: Client Protocol](https://www.rfc-editor.org/rfc/rfc2812)
- [Modern IRC Client Protocol](https://modern.ircdocs.horse/)
- [Common IRC Connection Errors (DALnet, in French)](https://docs.dal.net/docs/connectionfr.html)
- [IRC (Internet Relay Chat) Server (Medium)](https://medium.com/@mohcin.ghalmi/irc-server-internet-relay-chat-bd08e4f469f8)
- [Programmation réseau via socket en C (Codequoi, in French)](https://www.codequoi.com/programmation-reseau-via-socket-en-c/)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [`poll(2)` Linux manual page](https://man7.org/linux/man-pages/man2/poll.2.html)
- [Video reference for ft_irc (YouTube)](https://www.youtube.com/watch?v=hDLvHKEASRE)

### Team organization

We used Notion to organize our work as a team. [IRC project workspace](https://app.notion.com/p/IRC-423b8bf5df8180bbb625f834c625ca05)

### AI usage

AI was used for this documentation task to organize the README, improve its English wording, and cross-check documented features against the current source code and project subject. The resulting content was reviewed against the implementation before being added to the repository.
