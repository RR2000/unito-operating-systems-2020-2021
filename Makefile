all:
	gcc -std=c89 -pedantic main.c -o main.o -c
	gcc -std=c89 -pedantic libraries/map.c -o libraries/map.o -c
	gcc -std=c89 -pedantic libraries/messages.c -o libraries/messages.o -c
	gcc -std=c89 -pedantic libraries/semaphore.c -o libraries/semaphore.o -c
	gcc -std=c89 -pedantic libraries/stats.c -o libraries/stats.o -c
	gcc -std=c89 -pedantic -o TaxicabGame main.o libraries/map.o libraries/messages.o libraries/semaphore.o libraries/stats.o
	
