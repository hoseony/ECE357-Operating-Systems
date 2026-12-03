all: nolock lock shellgame

nolock:
	gcc tas64.S spinlock.c spinlocktest.c -o nolock

lock:
	gcc -DUSE_LOCK tas64.S spinlock.c spinlocktest.c -o lock

shellgame:
	gcc tas64.S spinlock.c sem.c shellgame.c -o shellgame

clean: 
	rm -f nolock lock shellgame
