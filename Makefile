##
## EPITECH PROJECT, 2026
## G-CPE-200-BDX-2-1-amazed-1
## File description:
## Makefile
##

CC = clang
CFLAGS = -Wall -Wextra -Iinclude
NAME = wolf3d

# COMMON_SRC = 

# SRC = $(COMMON_SRC)
SRC += src/main.c

TEST_SRC = $(COMMON_SRC)
# TEST_SRC += 

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LIB)

# lib:
# 	make -C src/lib

coding-style:
	epiclang -o $(NAME) $(SRC) -Iinclude

unit_tests: fclean
	gcc -o unit_tests $(TEST_SRC) $(CFLAGS) --coverage -lcriterion

tests_run: unit_tests
	./unit_tests

coverage: tests_run
	gcovr --exclude tests/

clean:
	rm -f $(OBJ)
	rm -f *.gcda *.gcno
	rm -f unit_tests

bear: fclean
	bear -- make
	make fclean

fclean: clean
	rm -f $(NAME)

re: fclean all

.SILENT: $(NAME) lib unit_tests tests_run coverage clean fclean
.PHONY: coding-style unit_tests tests_run coverage clean fclean
