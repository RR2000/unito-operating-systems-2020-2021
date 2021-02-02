#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#include "map.h"

void createInitSemByMap(struct s_map map);
void reserveSemaphore(int num, int timeout);
void releaseSemaphore(int num);
void destroySemaphores();

#endif /*SEMAPHORE_H*/
