CFLAGS = -Wall -Werror -Wextra
DEBUG_CFLAGS = -g3 -fsanitize=address
TARGET = my_blockchain

SRC = my_blockchain.c string_functions.c my_readline.c command_validation.c list_functions.c blockchain_init_helpers.c block_list_helpers.c sync_functions.c

all: $(TARGET)

$(TARGET): $(SRC)
	gcc $(CFLAGS) -o $(TARGET) $(SRC)

debug: CFLAGS += $(DEBUG_CFLAGS)
debug: re

clean:
	rm -f *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all