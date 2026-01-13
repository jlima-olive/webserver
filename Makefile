CXX			= c++

CXXFLAGFS	= -Wall -Wextra -Werror -std=c++98

NAME		= webserv

SRC_FILES	= main.cpp

OBJ_FILES	= ${SRC_FILES:.cpp=.o}

all: ${NAME}

teste:
	${CXX} ${CXXFLAGFS} client.cpp -o client
	${CXX} ${CXXFLAGFS} server.cpp -o server

${NAME}: ${OBJ_FILES}
	${CXX} ${CXXFLAGFS} ${OBJ_FILES} -o ${NAME}

clean:
	rm -fr ${OBJ_FILES}

fclean: clean
	rm -fr ${NAME}

re: fclean all

r: clear fclean all

clear:
	clear

.PHONY: clear all clean fclean re
