CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -Iinclude -g
TARGET  = maze
SRC     = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)
OBJ     = $(patsubst src/%.c,build/%.o,$(SRC))

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

build/%.o: src/%.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET) 15 25 labyrinthe.html

valgrind: $(TARGET) | build
	valgrind --leak-check=full --error-exitcode=1 ./$(TARGET) 15 25 build/valgrind.html

test: $(TARGET)
	sh tests/run_tests.sh ./$(TARGET)

clean:
	rm -rf build $(TARGET) *.html *.xml

.PHONY: all run valgrind test clean
