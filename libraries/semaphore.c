#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include "semaphore.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define KEY 0x2204

struct timespec {
   time_t sec;        /* seconds */
   long   nsec;       /* nanoseconds */
};

union semun{
    int val;
    struct semid_sd* buf;
    unsigned short* array;
    struct seminfo* __buf;
};

void createSemaphores(int num){
    int id;
    
    id = semget(KEY, num, 0666 | IPC_CREAT);
    if(id == -1){
        printf("\nErrore fatale durante createSemaphores(), semget(%X, %d, 0666 | IPC_CREAT), errno = %s\n",KEY, num, strerror(errno));
        exit(EXIT_FAILURE);
    }
}


void initSemaphore(int num, int max){ /*imposta al semaforo num una massima disponibilita' di max*/
    union semun arg;
    int id;
    
    id = semget(KEY, num, 0666);
    if(id == -1){
        printf("\nErrore fatale durante initSemaphore(), semget(%X, %d, 0666), errno = %s\n",KEY, num, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    arg.val = max;
    
    if(semctl(id, num, SETVAL, arg) == -1){
        printf("\nErrore fatale durante initSemaphore(), semctl(%d, %d, SETVAL, arg.val = %d), errno = %s\n", id, num, max, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
}

void createInitSemByMap(struct s_map map){
    int num = 0, id;

    int x, y;
    for(x = 0; x < SO_WIDTH; x++)
        for(y = 0; y < SO_HEIGTH; y++)
            if(map.cells[x][y].capacity != -1)
                num++;
    
    id = semget(KEY, num, 0666 | IPC_CREAT);
    if(id == -1){
        printf("\nErrore fatale durante createInitSemByMap(), semget(%X, %d, 0666 | IPC_CREAT), errno = %s\n",KEY, num, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    for(x = 0; x < SO_WIDTH; x++){
        for(y = 0; y < SO_HEIGTH; y++){
            if(map.cells[x][y].capacity != -1)
                initSemaphore(map.cells[x][y].sem_num, map.cells[x][y].capacity);
        }
    }
    
}

void reserveSemaphore(int num, int timeout){
    struct timespec to;
    struct sembuf sops;
    int res, id;
    
    id = semget(KEY, num, 0666);
    if(id == -1){
        printf("\nErrore fatale durante reserveSemaphore(), semget(%X, %d, 0666), errno = %s\n",KEY, num, strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    sops.sem_num = num;
    sops.sem_op = -1;
    sops.sem_flg = 0;
    
    to.sec = timeout;
    to.nsec = 0;
    
    if(semtimedop(id, &sops, 1, &to) == -1 && errno != 4){
        printf("\nErrore fatale durante reserveSemaphore(), semtimedop(%d, &sops, 1, &to), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

void releaseSemaphore(int num){
    struct sembuf sops;
    int id, res;
    
    id = semget(KEY, num, 0666);
    if(id == -1){
        printf("\nErrore fatale durante releaseSemaphore(), semget(%X, %d, 0666), errno = %s\n",KEY, num, strerror(errno));
        exit(EXIT_FAILURE);
    }
        
    sops.sem_num = num;
    sops.sem_op = +1;
    sops.sem_flg = 0;
    
    if(semop(id, &sops, 1) == -1){
        printf("\nErrore fatale durante releaseSemaphore(), semop(%d, &sops, 1), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

void destroySemaphores(){
    int id = semget(KEY, 1, 0666);
    if(id == -1){
        printf("\nErrore fatale durante destroySemaphore(), semget(%X, 1, 0666), errno = %s\n",KEY, strerror(errno));
        exit(EXIT_FAILURE);
    }
    if(semctl(id, 0, IPC_RMID) == -1){
        printf("\nErrore fatale durante destroySemaphores(), semctl(%d, 0, IPC_RMID), errno = %s\n", id, strerror(errno));
        exit(EXIT_FAILURE);
    }
}
























