CC = clang
CFLAGS = -Wall -pedantic

build:
	mkdir -p build

lib: build
	$(CC) $(CFLAGS) -c -o build/array_dinamico.o array_dinamico.c
	$(CC) $(CFLAGS) -c -o build/element.o element.c

main: lib
	$(CC) $(CFLAGS) -o build/main build/array_dinamico.o build/element.o main.c