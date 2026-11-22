all: nolock lock

nolock:
	gcc tas64.S spinlock.c spinlocktest.c -o nolock

lock:
	gcc -DUSE_LOCK tas64.S spinlock.c spinlocktest.c -o lock

clean: 
	rm -f nolock lock
