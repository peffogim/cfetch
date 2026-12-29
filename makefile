CC = gcc
SRC = cfetch.c
DEST = cfetch

all:
	$(CC) $(SRC) -o $(DEST)

run:
	./$(DEST)
