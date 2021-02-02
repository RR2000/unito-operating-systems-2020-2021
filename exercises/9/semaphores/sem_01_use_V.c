#include "semaphores.h"

int V(int semId){
    struct sembuf sops;
    
    sops.sem_num = 0;
    sops.sem_op = +1;
    sops.sem_flg = 0;
    
    return semop(semId, &sops, 1);
}
