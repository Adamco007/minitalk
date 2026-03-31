# Compiler
CC = cc

# Compiler flags
CFLAGS = -g -Wall -Wextra -Werror

# Source files
SERVER_SRC = server.c utils.c
CLIENT_SRC = client.c utils.c

# Object files
SERVER_OBJ = $(SERVER_SRC:.c=.o)
CLIENT_OBJ = $(CLIENT_SRC:.c=.o)

# Output binaries
SERVER_BIN = server
CLIENT_BIN = client

# Default target
all: $(SERVER_BIN) $(CLIENT_BIN)

# Build server
$(SERVER_BIN): $(SERVER_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Build client
$(CLIENT_BIN): $(CLIENT_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compile .o files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up .o files
clean:
	rm -f $(SERVER_OBJ) $(CLIENT_OBJ)

# Remove executables
fclean: clean
	rm -f $(SERVER_BIN) $(CLIENT_BIN)

# Phony targets
.PHONY: all clean fclean
