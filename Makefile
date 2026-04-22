CC = gcc
CFLAGS = -Wall -Wextra -g

SRCS = main.c rpc.c handlers.c hover.c cJSON.c
TARGET = unnameable-lsp

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
