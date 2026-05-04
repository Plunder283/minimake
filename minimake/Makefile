CC=gcc
FLAGS=-Wall -Wextra -fsanitize=address -g

minimake:
	$(CC) $(FLAGS) main.c parser.c debug.c utils.c -o minimake

clean:
	$(RM) minimake