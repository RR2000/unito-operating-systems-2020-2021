#ifndef SEMAPHORES_H
#define SEMAPHORES_H

#include <sys/sem.h>
#define KEY 0x220400

union semun{
    int val;
    struct semid_sd* buf;
    unsigned short* array;
    struct seminfo* __buf;
};

int createSem();
int V(int semId); /*release*/
int P(int semId); /*reserve*/
int removeSem(int semId);

#endif /*SEMAPHORES_H*/
