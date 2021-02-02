#include <stdlib.h>
#include <stdio.h>
#include<sys/wait.h> 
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
                
            int buffer[10];
            
            read(filedes[0], buffer, sizeof(buffer));
            
            int c;
            for(c = 0; c < 10; c++)
                printf("%d) %d\n", c+1, buffer[c]);
            
            exit(0);
            break;
        default: //parent
            if(close(filedes[0]) == -1) //chiude lettura
                printf("errore");
                
            int numeri[10];
            for(c = 0; c < 10; c++)
                numeri[c] = c;
            
            write(filedes[1], numeri , sizeof(numeri));
            
            wait(NULL);
            break;
    }
    exit(EXIT_SUCCESS);
}
