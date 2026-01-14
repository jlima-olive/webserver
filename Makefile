CXX			= c++

CXXFLAGS	= -Wall -Wextra -Werror -std=c++98

NAME		= webserv

SRC_FILES	= http_server.cpp

OBJ_FILES	= ${SRC_FILES:.cpp=.o}

all: ${NAME}

teste: tcp_client.o tcp_server.o
	${CXX} ${CXXFLAGS} tcp_client.o -o tcp_client
	${CXX} ${CXXFLAGS} tcp_server.o -o tcp_server

${NAME}: ${OBJ_FILES}
	${CXX} ${CXXFLAGS} ${OBJ_FILES} -o ${NAME}

clean:
	rm -fr ${OBJ_FILES}

fclean: clean
	rm -fr ${NAME}

re: fclean all

r: clear fclean all

clear:
	clear

.PHONY: clear all clean fclean re
