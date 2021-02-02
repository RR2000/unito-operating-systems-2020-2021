#include "messages.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <errno.h>
#include <string.h>

#define KEY 0x22041206

struct s_req{
    long mtype;
    struct s_point points[2];
};

void sendRequest(struct s_point start, struct s_point end){
    int id;
    struct s_req req;
    
    req.mtype = 1;
    req.points[0] = start;
    req.points[1] = end;
    
    id = msgget(KEY, 0666 | IPC_CREAT);
    
    if(id == -1){
        printf("\nErrore fatale durante sendRequest(), id = -1, errno = %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    if(msgsnd(id, &req, sizeof(req) - sizeof(long), 0) == -1){
        printf("\nErrore fatale durante sendRequest(), msgsnd() = -1, errno = %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }

}

int reciveRequest(struct s_point *start, struct s_point *end){
    struct s_req req;
    int id, res;
    
    id = msgget(KEY, 0666 | IPC_CREAT);
    
    if(id == -1){
        printf("\nErrore fatale durante sendRequest(), id = -1, errno = %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    res = msgrcv(id, &req, sizeof(req) - sizeof(long), 1, 0);
    
    
    
    *start = req.points[0];
    *end = req.points[1];
    
    return res;
}

void destroyRequests(){
    int id;
    
    id = msgget(KEY, 0666 | IPC_CREAT);
    
    if(id == -1){
        printf("\nErrore fatale durante destroyRequests(), id = -1, errno = %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    
    if(msgctl(id, IPC_RMID, NULL) == -1){
        printf("\nErrore fatale durante destroyRequests(), msgctl() = -1, errno = %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
}























