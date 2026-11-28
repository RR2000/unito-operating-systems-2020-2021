CC = gcc
CFLAGS = -std=c89 -pedantic

all:
	$(CC) $(CFLAGS) main.c -o main.o -c
	$(CC) $(CFLAGS) libraries/map.c -o libraries/map.o -c
	$(CC) $(CFLAGS) libraries/messages.c -o libraries/messages.o -c
	$(CC) $(CFLAGS) libraries/semaphore.c -o libraries/semaphore.o -c
	$(CC) $(CFLAGS) libraries/stats.c -o libraries/stats.o -c
	$(CC) $(CFLAGS) -o TaxicabGame main.o libraries/map.o libraries/messages.o libraries/semaphore.o libraries/stats.o

clean:
	rm -f TaxicabGame main.o libraries/*.o

.PHONY: all clean
