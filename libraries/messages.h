#ifndef MESSAGES_H
#define MESSAGES_H

struct s_point{
    int x;
    int y;
};

void sendRequest(struct s_point start, struct s_point end);

int reciveRequest(struct s_point *start, struct s_point *end);


#endif /*MESSAGES_H*/
