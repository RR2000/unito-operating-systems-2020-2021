#include "semaphores.h"

int removeSem(int semId){
    return semctl(semId, 0, IPC_RMID);
}
