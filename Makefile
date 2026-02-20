CC = clang
CFLAGS = -Wall -Wextra -Werror
NAME = my_hunter
CSFML = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio
SRC = \
	main.c \
	my_hunter.c \
	fonction_princ.c \
	game.c
OBJ	= $(SRC:.c=.o)

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CSFML)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
