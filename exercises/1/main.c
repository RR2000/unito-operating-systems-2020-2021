#define NUM_KIDS 20

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h> 

int main(int argc, char *argv[]) {
    int c;
    int pidChild;
    int status;
    int somma = 0;
    for(c = 0; c < NUM_KIDS; c++){
        if(fork() == 0){
            pidChild = getpid();
            srand(pidChild);
            exit((rand()%6)+1);
        }else{
            wait(&status);
            somma += WEXITSTATUS(status);
        }
    }
    
    printf("%i\n", somma);
}
