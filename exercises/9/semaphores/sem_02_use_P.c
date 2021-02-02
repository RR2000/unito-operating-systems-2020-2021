#include "semaphores.h"

int P(int semId){
    struct sembuf sops;
    
    sops.sem_num = 0; /*numero semaforo sul quale eseguire l'operazione*/
    sops.sem_op = -1; /*L'operazione è sottrarre di uno*/
    sops.sem_flg = 0; /*Nessun flag*/
    
    return semop(semId, &sops, 1); /*L'uno è la lunghezza di sops (puo' essere un array)*/
}

