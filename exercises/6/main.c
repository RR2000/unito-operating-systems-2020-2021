#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h> 
#include <unistd.h>
#include <string.h>
#define NUM_KIDS 5
#define MAX_NUM 1000

struct childInfo{
    int number;
    int pid;
};

void childCode(int[]);
void handler(int);

int main(int argv, char args[]){
    int filedes[2]; //0: lettura, 1: scrittura
    
    pipe(filedes);
    
    int children[NUM_KIDS];
    int i;
    for(i = 0; i < NUM_KIDS; i++){
        switch((children[i] = fork())){
            case -1:
                exit(EXIT_FAILURE);
            case 0: //child
                childCode(filedes);
                break;
            default: //parent
                break;
        }
    }
    int figliRimanenti = NUM_KIDS;
    struct childInfo my_children[NUM_KIDS];
    
    if(close(filedes[1]) == -1) //chiude scrittura
        printf("errore");
    
    int buffer;
    do{
        printf("------\n");
        struct childInfo child_buff;
        
        struct childInfo wrostChild;
        wrostChild.pid = 0;
        wrostChild.number = MAX_NUM;
        
        int c_figlio = 0;
        while(c_figlio < figliRimanenti){
            if(read(filedes[0], &child_buff, sizeof(child_buff)) > 0){
                memcpy(&my_children[c_figlio], &child_buff, sizeof(struct childInfo));
                
                printf("%d - ricevuto numero %d\n", my_children[c_figlio].pid, my_children[c_figlio].number);
                c_figlio++;
            }
        }
        
        
        for(i = 0; i < figliRimanenti; i++){
            if(my_children[i].number < wrostChild.number){
                memcpy(&wrostChild, &my_children[i], sizeof(struct childInfo));
            }
        }
        
        for(i = 0; i < figliRimanenti; i++){
                fflush(stdout);
                
                if(my_children[i].pid == wrostChild.pid)
                    kill(my_children[i].pid, SIGINT);
                else
                    kill(my_children[i].pid, SIGUSR1);
                    
        }
        
        figliRimanenti--;
    }while(figliRimanenti > 0);
    
    exit(EXIT_SUCCESS);
}

void childCode(int filedes[]){
    if(close(filedes[0]) == -1) //chiude lettura
        printf("errore");
                
    srand(getpid());
    
    while(1){
        struct childInfo my_info;
        
        my_info.pid = getpid();
        my_info.number =  rand()%(MAX_NUM+1);

        write(filedes[1], &my_info , sizeof(my_info));

        struct sigaction sa;
        sigset_t mask;

        sa.sa_handler = handler;
        sa.sa_flags = 0;
        sigemptyset(&mask);
        sigaddset(&mask, SIGINT);
        sigaddset(&mask, SIGUSR1);
        sa.sa_mask = mask;


        sigaction(SIGUSR1, &sa, NULL);
        sigaction(SIGINT, &sa, NULL);


        sigset_t user_mask;
        sigfillset(&user_mask);
        sigdelset(&user_mask, SIGUSR1);
        sigdelset(&user_mask, SIGINT);


        sigsuspend(&user_mask); //Se acchiappo un SIGUSR1 o un SIGINT
            
        printf("%d - ricevuto SIGUSR1!\n", getpid());
        fflush(stdout);
    }
    
    exit(EXIT_SUCCESS);
                
}

void handler(int signal){
    if(signal == SIGINT){
        printf("%d - gestitio SIGINT\n", getpid());
        fflush(stdout);
        exit(0);
    }else if(signal == SIGUSR1){
        printf("%d - gestitio SIGUSR1\n", getpid());
        fflush(stdout);
        
    }
}
















