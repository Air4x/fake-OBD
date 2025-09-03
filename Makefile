fake: main.o
	gcc -o fake main.o

main.o: main.c
	gcc -c main.c

TAGS: main.c
	etags main.c
