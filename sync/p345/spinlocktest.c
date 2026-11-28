#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

#ifdef USE_LOCK
 #include "spinlock.h"
#endif

#define NPROC 16

struct shared {
    volatile char lock;
    volatile long long int counter;
};

int main() {
    /* initialize shared memory */
    struct shared *sh = mmap(NULL, sizeof(struct shared), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    sh->lock = 0;
    sh->counter = 0;

    /* creating multiple children */
    int pid;

    for (int i = 0; i < NPROC; i++) {
        switch(pid = fork()) {
            case -1: { /* fork failed */
                fprintf(stderr, "error: Can not fork: %s\n", strerror(errno));
                _exit(1);
            }

            case 0: {  /* child */
                for (int j = 0; j < 100000000; j++) {
                    #ifdef USE_LOCK
                        spin_lock(&sh->lock);
                        sh->counter++;
                        spin_unlock(&sh->lock);
                    #else 
                        sh->counter++;
                    #endif 
                }
                exit(0);
            }

            default: { /* parent */
                break;
            }
        }
    }

    for(int i = 0; i < NPROC; i++) {
        wait(NULL);
    }

    printf("counter: %lld\n", sh->counter);

    return 0;
}
