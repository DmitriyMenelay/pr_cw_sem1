CC = gcc
CFLAGS = -Wall -Wextra
DEBUG_FLAGS = -Wall -Wextra -g -fsanitize=address,undefined -fno-omit-frame-pointer

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c =.o)

all: cw

cw: $(OBJS)
	$(CC) $(OBJS) -o $@

%.o: %.c
	$(CC) $(DEBUG_FLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) cw

.PHONY: all clean
