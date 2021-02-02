all:
	gcc -std=c89 -pedantic main.c -o main.o -c
	gcc -std=c89 -pedantic semaphores/sem_00_gen.c -o semaphores/sem_00_gen.o -c
	gcc -std=c89 -pedantic semaphores/sem_01_use_V.c -o semaphores/sem_01_use_V.o -c
	gcc -std=c89 -pedantic semaphores/sem_02_use_P.c -o semaphores/sem_02_use_P.o  -c
	gcc -std=c89 -pedantic semaphores/sem_03_rm.c -o semaphores/sem_03_rm.o -c
	gcc -std=c89 -pedantic -o Semaphores main.o semaphores/sem_00_gen.o semaphores/sem_01_use_V.o semaphores/sem_02_use_P.o semaphores/sem_03_rm.o
