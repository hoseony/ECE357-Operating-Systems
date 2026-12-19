all: 2a 2b 2c

2a:
	gcc p2a.c -o p2a

2b: 
	as --64 -o p2b.o p2b.s
	ld -m elf_x86_64 -o p2b p2b.o

2c:
	as --64 -o p2c.o p2c.s
	ld -m elf_x86_64 -o p2c p2c.o

clean:
	rm -f p2a p2b.o p2b p2c.o p2c
