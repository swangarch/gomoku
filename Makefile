CPPC = c++

CFLAG = -Wall -Wextra -Werror -std=c++20

INCLUDES = -Iincludes \
		-I$$(brew --prefix sfml)/include \

LINKS = -L$$(brew --prefix sfml)/lib \
	-lsfml-graphics -lsfml-window -lsfml-system

SRCS = src/Gomoku.cpp \
	src/Solver.cpp \
	src/UI.cpp \
	src/main.cpp

OBJS = $(SRCS:.cpp=.o)

NAME = Gomoku

all: $(NAME)

$(NAME): $(OBJS)
	$(CPPC) $(CFLAG) $(OBJS) $(LINKS) -o $(NAME)

%.o:%.cpp
	$(CPPC) $(INCLUDES) $(CFLAG) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

install-fedora:
	sudo dnf install -y SFML-devel

install-debian:
	sudo apt-get install -y libsfml-dev

install-mac:
	brew install sfml -y

.PHONY: all clean fclean re
