CC = clang
CFLAGS = -Wall -pedantic
BUILD_DIR = build

build:
	mkdir -p $(BUILD_DIR)

element: build element.c
	$(CC) $(CFLAGS) -c -o $(BUILD_DIR)/element.o element.c

matriz: element matriz.c
	$(CC) $(CFLAGS) -c -o $(BUILD_DIR)/matriz.o matriz.c

main: matriz main.c
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/main $(BUILD_DIR)/element.o $(BUILD_DIR)/matriz.o main.c

clean:
	rm -rf $(BUILD_DIR)