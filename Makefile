CC = gcc
CFLAGS = -Wall -Wextra -Isrc

SRCS = src/main.c src/parser.c src/history.c src/commands.c src/system_utils.c
OBJS = $(SRCS:.c=.o)
TARGET = orbit

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
