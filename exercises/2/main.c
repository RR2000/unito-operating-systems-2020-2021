#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/stat.h> 

#define VEC_SIZE 4

int main(int argc, char *argv[]) {
    char *argVec[VEC_SIZE] = {"buongiornissimo", "sciao", "ciao", NULL};
    char *envVec[VEC_SIZE] = {"caffeeeeee", "belo", "Raoul", NULL};

    if(fork() == 0){//figlio
        execvp("./figlio.out", argVec);
        printf("%i", errno);
        wait(NULL);
    }else{//padre
    }
    
}
