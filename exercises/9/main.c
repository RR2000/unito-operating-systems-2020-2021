#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "semaphores/semaphores.h"

int main (int argv, char* args[]){
    int id = createSem(0);
    
    printf("%d: %d\n", id, errno);
    
    printf("%d: %d\n", P(id), errno);
    
    printf("%d: %d\n", V(id), errno);
    
    printf("%d: %d\n", P(id), errno);
    
    

    return 0;
}
