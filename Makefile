CC = gcc
CFLAGS = -Iinclude -Wall -Wextra
SRC = src/main.c src/graph.c src/modularity.c src/fastgreedy.c src/louvain.c src/myalgo.c src/label.c
OUT = karate

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run: all
	./$(OUT)

clean:
	rm -f $(OUT)