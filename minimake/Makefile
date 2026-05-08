CC=gcc
FLAGS=-Wall -Wextra -fsanitize=address -g
dependencies=parser/parser.c debug/debug.c utils/utils.c cli/pretty_print.c exec/exec.c

all: minimake

minimake:
	$(CC) $(FLAGS) main.c $(dependencies) -o minimake

clean:
	$(RM) minimake