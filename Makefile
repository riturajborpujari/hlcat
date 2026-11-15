CC=gcc
CFLAGS=-std=c23

hlcat: main.c sv.h utils.h tokenizer.h keywords.h
	$(CC) $(CFLAGS) -o hlcat main.c
