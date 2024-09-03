CFLAGS = -Wall -Werror -Wextra
DEBUG_CFLAGS = -g3 -fsanitize=address
TARGET = my_blockchain

SRC = my_blockchain.c string_functions.c my_readline.c command_validation.c list_functions.c add_and_remove_block.c block_list_helpers.c blockchain_init_helpers.c sync_functions.c remove_nodes.c blockchain_storage.c free_blockchain.c node_helpers.c utils.c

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
