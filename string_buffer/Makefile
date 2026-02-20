CC = clang
CFLAGS = -Wall -pedantic

build:
	mkdir -p build

array_dinamico: build
	$(CC) $(CFLAGS) -c -o build/array_dinamico.o inc/array_dinamico.c
	$(CC) $(CFLAGS) -c -o build/element.o inc/element.c

string_buffer: array_dinamico
	$(CC) $(CFLAGS) -c -o build/string_buffer.o string_buffer.c

main: string_buffer
	$(CC) $(CFLAGS) -o build/main main.c build/string_buffer.o build/element.o build/array_dinamico.o

clean:
	rm -rf build