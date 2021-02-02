#include "msg_int.h"
#include <stdio.h>
#include <sys/msg.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>

void send_message(){
    int id;
    struct struct_message message;
    
    if((id = msgget(ftok("main.c",'R'), IPC_CREAT | S_IRUSR | S_IWUSR)) == -1)
        printf("Error during msgget(): %s\n", strerror(errno));
    else{
        char text[sizeof(message.mtext)];
        int type;
        
        printf("Inserire numero messaggio: ");
        scanf("%d", &type);
        printf("Inserire testo messaggio: ");
        scanf("%s", text);
        
        message.mtype = type;
        memcpy(message.mtext, text, sizeof(message.mtext));
        
        if(msgsnd(id, &message, sizeof(message.mtext) , 0) < 0)
            printf("Error during msgsnd(): %s\n", strerror(errno));
        else
            printf("'%s' spedito con successo!\n", message.mtext);
    }
    
}


