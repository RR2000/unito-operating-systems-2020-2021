#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

int main(int argv, char args[]){
    int filedes[2]; //0: lettura, 1: scrittura
    
    pipe(filedes);
    
    switch(fork()){
        case -1:
            exit(EXIT_FAILURE);
        case 0: //child
            if(close(filedes[1]) == -1) //chiude scrittura
                printf("errore");
                
            char buffer[255];
            
            read(filedes[0], buffer, sizeof(buffer));
            
            printf("Papa' mi ha detto: %s\n", buffer);
            
            break;
        default: //parent
            if(close(filedes[0]) == -1) //chiude lettura
                printf("errore");
            
            write(filedes[1], "Non correre!", sizeof("Non correre!"));
            
            break;
    }
    exit(EXIT_SUCCESS);
}
