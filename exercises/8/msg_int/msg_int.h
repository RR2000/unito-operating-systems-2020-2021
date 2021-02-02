#ifndef MSG_INT_H_
#define MSG_INT_H_


struct struct_message{
    long mtype;
    char mtext[255];
};

void send_message();
void recive_message();

#endif /* MSG_INT_H_ */
