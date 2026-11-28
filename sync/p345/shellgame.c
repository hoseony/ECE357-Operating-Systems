#include "sem.h"

#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

struct Shells {
    struct sem shell[3];
};

/* behavior of the tasks (treat 0: A, 1: B, 2: C)
 * Task #1: A -> B
 * Task #2: A -> C
 * Task #3: B -> A
 * Task #4: B -> C
 * Task #5: C -> A
 * Task #6: C -> B
 */

/* Global Variables */
int my_procnum;         // custom virtual processor number
int handler_count = 0;  // count how many times SIGUSR1 handler ran for that processor

const int shell_from[] = {0, 0, 1, 1, 2, 2};
const int shell_to[]   = {1, 2, 0, 2, 0, 1};

/* helper function to set up a task */
void task(struct sem *from, struct sem *to, int moves) {
    for (int i = 0; i < moves; i ++) {
        sem_wait(from);
        sem_inc(to);
    }
}

/* signal handler for SIGUSR1 */
void wakeup(int sig) {
    handler_count++;
}

/* main program */
int main(int argc, char *argv[]) {
    /* get command line argument */
    if (argc != 3) {
        fprintf(stderr, "usage: %s initial-pebble-count number-of-moves", argv[0]);
        return 1;
    }

    int pebbles = atoi(argv[1]);
    int moves = atoi(argv[2]);


    /* initialize shared memory */
    struct Shells *sh = mmap(NULL, sizeof(struct Shells), 
            PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    for(int i = 0; i < 3; i++)
        sem_init(&sh->shell[i], pebbles);
   
    /* create tasks */
    int pid;

    for (int i = 0; i < 6; i++) {
        switch(pid = fork()) {
            case -1: { /* error */
                fprintf(stderr, "error: Can not fork: %s\n", strerror(errno));
                _exit(1);
            }

            case 0: { /* child */
                my_procnum = i;
                signal(SIGUSR1, wakeup);
                fprintf(stderr, "VCPU %d starting, pid %d\n", i, getpid());
                task(&sh->shell[shell_from[i]], &sh->shell[shell_to[i]], moves);
                fprintf(stderr, "VCPU %d done, signal handler was invoked %d times\n", i, handler_count);
                exit(0);
            }

            default: { /* parent: keep forking */
                break;
            }
        }
    }

    fprintf(stderr, "Parent forked all childern, waiting\n");

    int ws;
    for (int i = 0; i < 6; i++) {
        pid = wait(&ws);
        if (pid < 0) {
            fprintf(stderr, "error: wait failed: %s\n", strerror(errno));
            continue;
        }
        if (WIFEXITED(ws)) {
            printf("Child pid %d exited w/ %d\n", pid, WEXITSTATUS(ws));
        } else {
            printf("Child pid %d did not exit normally\n", pid);
        }
    }

    for (int i = 0; i < 3; i++)
        printf("Shell %c: %d (started with %d)\n", 'A' + i, sh->shell[i].count, pebbles);

    fprintf(stderr, "Sem#\t val\t Sleeps\t Wakes\n");
    for (int i = 0; i < 3; i++) {
        fprintf(stderr, "%d\t %d\n", i, sh->shell[i].count);
        for (int j = 0; j < 6; j++) {
            fprintf(stderr, "\t VCPU %d\t %d\t %d\n", j, sh->shell[i].sleeps[j], sh->shell[i].wakes[j]);
        }
    }


    return 0;
}


