fake: main.o obd.o
	gcc -o fake main.o obd.o


main.o: main.c
	gcc -c main.c


obd.o: obd.c
	gcc -c obd.c

TAGS: main.c
	etags main.c


clean:
	rm *.o
	rm fake
