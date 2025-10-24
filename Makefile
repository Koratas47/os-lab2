CC = gcc
CFLAGS = -Wall -Wextra -std=c11
SRC_DIR = src
BIN_DIR = bin

all: $(BIN_DIR)/readfile $(BIN_DIR)/dirlist

$(BIN_DIR)/readfile: $(SRC_DIR)/readfile.c
	$(CC) $(CFLAGS) $< -o $@

$(BIN_DIR)/dirlist: $(SRC_DIR)/dirlist.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BIN_DIR)/*
