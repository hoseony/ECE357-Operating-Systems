#ifndef SEM_H
#define SEM_H

#include <sys/types.h>

#define N_PROC 64

struct sem {
    volatile char lock;    // lock protecting semaphore
    int count;             // semaphore value
    pid_t waiting[N_PROC]; // pid of waiting processes
    int sleeps[N_PROC];
    int wakes[N_PROC];
};

extern int my_procnum;

void sem_init(struct sem *s, int count);
int sem_try(struct sem *s);
void sem_wait(struct sem *s);
void sem_inc(struct sem *s);

#endif
