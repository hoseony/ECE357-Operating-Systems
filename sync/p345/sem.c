#include "sem.h"
#include "spinlock.h"

#include <unistd.h>
#include <signal.h>

void sem_init(struct sem *s, int count) {
    s->lock = 0;
    s->count = count;
    for (int i = 0; i < N_PROC; i++) {
        s->waiting[i] = 0;
    }
}

int sem_try(struct sem *s) {
    spin_lock(&s->lock);    

    if (s->count > 0) { // check if it is positive
        s->count--;     // yes -> decrement
        spin_unlock(&s->lock);
        return 1;
    }

    spin_unlock(&s->lock);
    return 0;
}

void sem_wait(struct sem *s) {
    // SIGUSR1 should wake it up from sleep (from sem_ic)

    // first, block the sigusr1 (so we do not miss it)
    sigset_t new_mask, old_mask;
    sigemptyset(&new_mask);
    sigaddset(&new_mask, SIGUSR1);
    sigprocmask(SIG_BLOCK, &new_mask, &old_mask);

    spin_lock(&s->lock);
    while (s->count == 0) {
        s->waiting[my_procnum] = getpid();

        spin_unlock(&s->lock);
        s->sleeps[my_procnum]++;

        // sigusr1 is unmasked here + sleep
        sigsuspend(&old_mask);

        // woken up by SIGUSR1, relock 
        // (since another waiting process may have taken it)
        spin_lock(&s->lock);
        s->wakes[my_procnum]++;
    }
    s->count--;
    s->waiting[my_procnum] = 0;
    spin_unlock(&s->lock);
    
    //restore the mask
    sigprocmask(SIG_SETMASK, &old_mask, NULL);
}

void sem_inc(struct sem *s) {
    spin_lock(&s->lock);
    s->count++;

    for (int i = 0; i < N_PROC; i++) {
        if (s->waiting[i] != 0) {
            // send SIGUSR1 (waking it up)
            kill(s->waiting[i], SIGUSR1);
            // not waiting anymore
            s->waiting[i] = 0;
        }
    }
    spin_unlock(&s->lock);
}
