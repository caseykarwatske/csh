csh: main.c builtins.c
	gcc -Wall -Werror -std=c99 -o csh main.c builtins.c
