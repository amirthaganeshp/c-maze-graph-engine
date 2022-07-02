CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2 -Iinclude
SAN_FLAGS ?= -fsanitize=address,undefined -fno-omit-frame-pointer

SRCS = src/graph.c src/maze_solver.c

.PHONY: all test test-asan clean

all: maze_cli

maze_cli: $(SRCS) src/main.c include/maze_graph.h
	$(CC) $(CFLAGS) $(SRCS) src/main.c -o $@

test: $(SRCS) tests/test_maze.c include/maze_graph.h
	$(CC) $(CFLAGS) $(SRCS) tests/test_maze.c -o test_maze
	./test_maze

test-asan: $(SRCS) tests/test_maze.c include/maze_graph.h
	$(CC) $(CFLAGS) $(SAN_FLAGS) $(SRCS) tests/test_maze.c -o test_maze
	./test_maze

clean:
	rm -f maze_cli test_maze *.o
