#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#include "string_functions.h"
#include "my_readline.h"
#include "command_validation.h"
#include "my_blockchain.h"
#include "block_list_helpers.h"

#define BLOCKCHAIN_SIZE 100
#define USER_COMMAND_SIZE 256
#define BACKUP_FILE "blockchain_backup.txt"

int main() 
{
    blockchain *blockchain = load_blockchain(BACKUP_FILE);

    char *initial_message = blockchain->count_of_items > 0
                                   ? "Restoring From Backup\n"
                                   : "No Backup Found: Starting New Blockchain\n";
    write_message(initial_message);

    char prompt[100];
    
    snprintf(prompt, sizeof(prompt), "[%s%d]>",
         blockchain->synchronized ? "s" : "-",
         blockchain->count_of_items);
    write_message(prompt);


    char *input = NULL;

    while ((input = my_readline(STDIN_FILENO)) != NULL) 
    {
        remove__newline(input);

        char **splitted_input = split_string(input);
        int cmd_status = validate_command(splitted_input);

        switch (cmd_status) 
        {
            case CMD_ADD_NODE:
                if (splitted_input[2] != NULL) 
                {
                    int nid = string_to_int(splitted_input[2]);
                    add_node(blockchain, nid, 1);
                } 
                else 
                {
                    write_message("nok: invalid arguments for add node\n");
                }
                break;

            case CMD_ADD_BLOCK:
                if (splitted_input[2] != NULL && splitted_input[3] != NULL) 
                {
                    add_block(blockchain, splitted_input[2], splitted_input[3], 1);
                } 
                else 
                {
                    write_message("nok: invalid arguments for add block\n");
                }
                break;

            case CMD_REMOVE_NODE:
                if (splitted_input[1] != NULL)
                {
                    remove_nodes(blockchain, splitted_input[2]);
                } 
                else 
                {
                    write_message("nok: invalid arguments for remove node\n");
                }
                break;

            case CMD_REMOVE_BLOCK:
                if (splitted_input[2] != NULL) 
                {
                    int nid = string_to_int(splitted_input[3]);
                    remove_block_from_node(blockchain, splitted_input[2], nid);
                } 
                else 
                {
                    write_message("nok: invalid arguments for remove block\n");
                }
                break;

            case CMD_LIST:
            case CMD_LIST_DETAILED:
                list_nodes(blockchain, cmd_status == CMD_LIST_DETAILED);
                break;

            case CMD_SYNC_BLOCKCHAIN:
                sync_all_nodes(blockchain);
                break;

            case CMD_EXIT:
                free(input);
                 for (int i = 0; splitted_input[i] != NULL; i++) 
        {
            free(splitted_input[i]);
        }
                free(splitted_input);
                write_message("Backing up blockchain...\n");
                save_blockchain(blockchain, BACKUP_FILE);
                free_blockchain(blockchain);
                return 0;

            case CMD_INVALID:
            default:
                write_message("nok: command not found\n");
                break;
        }

        for (int i = 0; splitted_input[i] != NULL; i++) 
        {
            free(splitted_input[i]);
        }

        free(splitted_input);

        snprintf(prompt, sizeof(prompt), "[%s%d]>",
             blockchain->synchronized == 1 ? "s" : "-",
             blockchain->count_of_items);
        write_message(prompt);

        free(input);
    }

    free_blockchain(blockchain);

    return 0;
}