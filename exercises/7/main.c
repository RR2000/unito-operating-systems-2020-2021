#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <string.h>
#include <errno.h>

struct struct_to_use{
    long mtype;
    char* mtext;
};

void print_msg_info(int id){
    struct msqid_ds buffer;
    if(msgctl(id, IPC_STAT, &buffer) < 0)
        printf("Error during msgctl(): %s\n", strerror(errno));
    printf("\nDIMENSIONE CODA: %li\n", buffer.msg_qbytes);
    printf("MESSAGGI IN CODA: %li\n", buffer.msg_qnum);
    printf("ULTIMO INVIO: %li\n", buffer.msg_stime);
}

int main(int argv, char args[]){ //RICORDARSI DI CHIUDERE IL MESSAGGIO ALTRIMENTI SI ROMPE TUTTO
   
    struct struct_to_use message_to_send;
    struct struct_to_use message_to_recive;
    
    int id;
    
    if((id = msgget(ftok("main.c",'R'), IPC_CREAT | S_IRUSR | S_IWUSR)) < 0)
        printf("Error during msgget(): %s\n", strerror(errno));
    
    print_msg_info(id);
    
    message_to_send.mtype = 1;
    message_to_send.mtext = "Hallo";
    if(msgsnd(id, &message_to_send, sizeof(message_to_send) , 0) < 0)
        printf("Error during msgsnd(): %s\n", strerror(errno));
    
    //sleep(10);
    print_msg_info(id);
    
    if(msgrcv(id, &message_to_recive, sizeof(struct struct_to_use), 0, 0) < 0)
        printf("Error during msgrcv(): %s\n", strerror(errno));
    
    printf("\n%s\n", message_to_recive.mtext);
    
    print_msg_info(id);
    
    if((msgctl(id, IPC_RMID, NULL)) < 0)
        printf("Error during msgget(): %s\n", strerror(errno));
}

























































