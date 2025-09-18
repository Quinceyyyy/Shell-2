##
## EPITECH PROJECT, 2024
## Makefile mini_shell1
## File description:
## Makefile to compile everything together
##

NAME = mysh

SRC = $(shell find . -name "*.c")

CFLAGS = -W -Wextra -Werror

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	gcc -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
