#include "msg_int.h"
#include <stdio.h>
#include <sys/msg.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>

void recive_message(){
    int id;
    int type;
    struct struct_message message;
    
    if((id = msgget(ftok("main.c",'R'), IPC_CREAT | S_IRUSR | S_IWUSR)) < 0)
        printf("Error during msgget(): %s\n", strerror(errno));
    
    printf("Inserire numero messaggio: ");
    scanf("%d", &type);
    
    if(msgrcv(id, &message, sizeof(message), -type, 0) <= 0)
        printf("Error during msgrcv(): %s\n", strerror(errno));
    else
        printf("Il messaggio ricevuto da %ld e': %s\n",message.mtype, message.mtext);
    
    
    if((msgctl(id, IPC_RMID, NULL)) == -1)
        printf("Error during msgget(): %s\n", strerror(errno));
}





















































