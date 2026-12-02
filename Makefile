CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2 -Iinclude -Isrc
LDFLAGS ?= -l:libraylib.so.550 -lm

SRCS = src/main.c src/game.c src/collision.c
OBJS = $(SRCS:.c=.o)
TARGET = joaozinho

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
