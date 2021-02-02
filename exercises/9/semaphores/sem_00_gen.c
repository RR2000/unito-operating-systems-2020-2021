#include "semaphores.h"

int createSem(){
    union semun arg;
    
    int semId = semget(KEY, 1, 0666 | IPC_CREAT);
    
    arg.val = 1;
    semctl(semId, 0, SETVAL, arg);
    
    return semId;
}
