#define BUFFER_SIZE 1024

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h> 
#include <fcntl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int childPid;
    int pippo = open("pippo.txt", O_RDONLY);
    char testo_da_leggere[BUFFER_SIZE] = "";
    char testo_da_scrivere[] = "Pollo";
    
    int size;
    
    if(pippo == -1)
        exit(EXIT_FAILURE);
    
    switch (childPid = fork()) {
        case -1:
            exit(EXIT_FAILURE);

        case 0://codice figlio
            pippo = open("pippo.txt", O_WRONLY);
            printf("Papa' aspetta che io scriva!\n");
            write(pippo, testo_da_scrivere, sizeof(testo_da_scrivere));
            
            break;
            
        default://codice padre
            while((childPid=wait(NULL)) != -1)
                continue;
                
            pippo = open("pippo.txt", O_RDONLY);
            size = read(pippo, testo_da_leggere, BUFFER_SIZE);
            if(size != 0)
                printf("Va bene! Hai scritto: '%s'\n", testo_da_leggere);
            break;
    }
    
    exit(EXIT_SUCCESS);

}
