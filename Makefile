all: target dump_mem

dump_mem: dump_mem.c
	gcc dump_mem.c -o dump_mem

target: target.c
	gcc target.c -o target

clean:
	rm target dump_mem