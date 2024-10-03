#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "my_blockchain.h"
#include "string_functions.h"
#include "command_validation.h"

void print_status(int synchronized, int count_of_items) 
{
    char *status = format_status(synchronized, count_of_items);
    write(STDOUT_FILENO, status, get_string_length(status));
    free(status);
}

void handle_command(blockchain *blockchain, char **splitted_input, int cmd_status) 
{
    switch (cmd_status) {
        case CMD_ADD_NODE:         
            {
                int nid = string_to_int(splitted_input[2]);
                add_node(blockchain, nid, 1);
            }
            break;

        case CMD_ADD_BLOCK:
            add_block(blockchain, splitted_input[2], splitted_input[3], 1);
            break;

        case CMD_REMOVE_NODE:
            remove_nodes(blockchain, splitted_input[2]);
            break;

        case CMD_REMOVE_BLOCK:
            {
                int nid = string_to_int(splitted_input[3]);
                remove_block_from_node(blockchain, splitted_input[2], nid);
            }
            break;

        case CMD_LIST:
        case CMD_LIST_DETAILED:
            list_nodes(blockchain, cmd_status == CMD_LIST_DETAILED);
            break;

        case CMD_SYNC_BLOCKCHAIN:
            sync_all_nodes(blockchain);
            break;

        case CMD_INVALID:
        default:
            printf("nok: command not found\n");
            break;
    }
}

void clean_up(char *input, char **splitted_input) 
{
    for (int i = 0; splitted_input[i] != NULL; i++) {
        free(splitted_input[i]);
    }
    
    free(splitted_input);
    free(input);
}

void handle_exit(blockchain *blockchain, const char *file_name, char *input, char **splitted_input) 
{
    printf("Backing up blockchain...\n");
    save_blockchain(blockchain, file_name);
    free_blockchain(blockchain);
    clean_up(input, splitted_input);
}