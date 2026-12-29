NAME = ircserv

CXX = c++

CXXFLAGS = -Wall -Werror -Wextra -Iinclude -std=c++98 -g

INCDIR = includes/
SRCDIR = src/
OBJDIR = obj/

HEADERS = $(INCDIR)Server.hpp $(INCDIR)Client.hpp $(INCDIR)Channel.hpp

SRCS = main.cpp Server.cpp Client.cpp Channel.cpp Commands.cpp

SRCS_WITH_SRCDIR = $(addprefix $(SRCDIR),$(SRCS))
OBJS = $(patsubst $(SRCDIR)%.cpp, $(OBJDIR)%.o, $(SRCS_WITH_SRCDIR))

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJDIR)%.o: $(SRCDIR)%.cpp $(HEADERS)
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re