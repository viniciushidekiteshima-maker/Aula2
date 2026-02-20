CC = clang
CFLAGS = -Wall -pedantic

build:
	mkdir -p build

array.o: build array.c array.h
	$(CC) $(CFLAGS) -c -o build/array.o array.c

main: build array.o main.c
	$(CC) $(CFLAGS) -o build/main build/array.o main.c

void_pointer_demo: build void_pointer_demo.c
	$(CC) $(CFLAGS) -o build/void_pointer_demo void_pointer_demo.c

clean:
	rm -rf build
