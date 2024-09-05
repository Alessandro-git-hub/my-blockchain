#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "string_functions.h"
#include "my_readline.h"
#include "command_validation.h"
#include "my_blockchain.h"
#include "block_list_helpers.h"

#define BACKUP_FILE "blockchain_backup.txt"

int main() {
    blockchain *blockchain = load_blockchain(BACKUP_FILE);

    const char *initial_message = blockchain->count_of_items > 0
        ? "Restoring From Backup\n"
        : "No Backup Found: Starting New Blockchain\n";

    printf("%s", initial_message);
    print_status(blockchain->synchronized, blockchain->count_of_items);

    char *input = NULL;

    while ((input = my_readline(STDIN_FILENO)) != NULL) {
        remove__newline(input);

        char **splitted_input = split_string(input);
        int cmd_status = validate_command(splitted_input);

        if (cmd_status == CMD_EXIT) {
            handle_exit(blockchain, BACKUP_FILE, input, splitted_input);
            return 0;
        }

        handle_command(blockchain, splitted_input, cmd_status);
        print_status(blockchain->synchronized, blockchain->count_of_items);
        clean_up(input, splitted_input);
    }

    free_blockchain(blockchain);
    return 0;
}