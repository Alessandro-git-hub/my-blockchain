#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
//#include <cstddef>

#include "string_functions.h"
#include "my_readline.h"
#include "command_validation.h"
#include "my_blockchain.h"

#define BLOCKCHAIN_SIZE 100
#define USER_COMMAND_SIZE 256
#define BACKUP_FILE "blockchain_backup.txt"

/*typedef struct block_node 
{
    char* block;
    struct block_node* next;
} block_node;

typedef struct blockchain_item 
{
    int node;
    block_node* blocks;
    struct blockchain_item* next;
} blockchain_item;

typedef struct blockchain 
{
    blockchain_item** items;
    int synchronized;
    int blockchain_size;
    int count_of_items;
} blockchain;*/

block_node* create_block_node(char* block) 
{
    block_node* new_block = (block_node*) malloc(sizeof(block_node));
    new_block->block = (char*) malloc(get_string_length(block) + 1);
    copy_string(new_block->block, block);
    new_block->next = NULL;
    return new_block;
}

blockchain_item* create_blockchain_item(int node) 
{
    blockchain_item* item = (blockchain_item*) malloc(sizeof(blockchain_item));
    item->node = node;
    item->blocks = NULL;
    item->next = NULL;
    return item;
}

blockchain* create_blockchain() 
{
    blockchain* new_blockchain = (blockchain*) malloc(sizeof(blockchain));
    new_blockchain->items = (blockchain_item**) malloc(BLOCKCHAIN_SIZE * sizeof(blockchain_item*));

    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) 
    {
        new_blockchain->items[i] = NULL;
    }

    new_blockchain->blockchain_size = BLOCKCHAIN_SIZE;
    new_blockchain->count_of_items = 0;
    new_blockchain->synchronized = 1;
    return new_blockchain;
}

blockchain_item* search_node(blockchain* blockchain, int node) 
{
    int index = node % BLOCKCHAIN_SIZE;
    blockchain_item* item = blockchain->items[index];

    while (item != NULL) 
    {
        if (item->node == node) 
        {
            return item;
        }

        item = item->next;
    }

    return NULL;
}

int are_block_lists_equal(block_node* head1, block_node* head2) 
{
    while (head1 != NULL && head2 != NULL) 
    {
        if (compare_lexicographically(head1->block, head2->block) != 0) 
        {
            return 0; 
        }

        head1 = head1->next;
        head2 = head2->next;
    }

    return (head1 == NULL && head2 == NULL);
}

void add_node(blockchain* blockchain, int node, int print_ok) 
{
    if (search_node(blockchain, node) != NULL) 
    {
        printf("nok: node already exists\n");
        return;
    }
    
    blockchain_item* new_item = create_blockchain_item(node);
    int index = node % BLOCKCHAIN_SIZE;
    
    new_item->next = blockchain->items[index];
    blockchain->items[index] = new_item;
    blockchain->count_of_items++;

    /*need to set sync flag to 0 only when blocks are added
    if (blockchain->count_of_items > 1) 
    {
        blockchain->synchronized = 0;
    }*/ 

    if(print_ok) {
       printf("OK\n");
    }
}


/*void list_nodes(blockchain *blockchain, int show_blocks) {
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) {
        blockchain_item *item = blockchain->items[i];
        while (item != NULL) {
            if (show_blocks) {
                printf("%d: ", item->node);
                block_node *current_block = item->blocks;
                while (current_block != NULL) {
                    printf("%s", current_block->block);
                    if (current_block->next != NULL) {
                        printf(", ");
                    }
                    current_block = current_block->next;
                }
                printf("\n");
            } else {
                printf("%d\n", item->node);
            }
            item = item->next;
        }
    }
}*/

void list_nodes(blockchain* blockchain, int show_blocks) 
{
    if (blockchain == NULL) 
    {
        printf("nok: no blockchain found\n");
        return;
    }

    if (!show_blocks) {
        for (int i = 0; i < blockchain->blockchain_size; i++) 
        {
            blockchain_item* item = blockchain->items[i];
            while (item != NULL) 
            {
                printf("%d\n", item->node);
                item = item->next;
            }
        }
    } else {
        for (int i = 0; i < blockchain->blockchain_size; i++) 
        {
            blockchain_item* item = blockchain->items[i];
            while (item != NULL) 
            {
                if (item->blocks != NULL) 
                {
                    printf("%d: ", item->node);
                    block_node* current_block = item->blocks;
                    int first = 1;
                    while (current_block != NULL) 
                    {
                        if (!first) 
                        {
                            printf(", ");
                        }
                        printf("%s", current_block->block);
                        current_block = current_block->next;
                        first = 0;
                    }
                    printf("\n");
                }
                item = item->next;
            }
        }

        for (int i = 0; i < blockchain->blockchain_size; i++) 
        {
            blockchain_item* item = blockchain->items[i];
            while (item != NULL) 
            {
                if (item->blocks == NULL) 
                {
                    printf("%d:\n", item->node);
                }
                item = item->next;
            }
        }
    }
}


int does_block_exist(blockchain_item* node_item, char* block) 
{
    block_node* current = node_item->blocks;
    while (current != NULL) 
    {
        if (compare_two_strings(current->block, block) == 0) 
        {
            return 1;
        }

        current = current->next;
    }

    return 0;
}

int does_block_exist_in_blockchain(blockchain* blockchain, char* block) {
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) {
        blockchain_item* item = blockchain->items[i];
        while (item != NULL) {
            block_node* current = item->blocks;
            while (current != NULL) {
                if (compare_two_strings(current->block, block) == 0) {
                    return 1;
                }
                current = current->next;
            }
            item = item->next;
        }
    }
    return 0;
}

void add_block_to_all_nodes(blockchain* blockchain, char* block) 
{
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) 
    {
        blockchain_item* item = blockchain->items[i];

        while (item != NULL) 
        {
            if (!does_block_exist(item, block)) 
            {
                block_node* new_block = create_block_node(block);
                new_block->next = item->blocks;
                item->blocks = new_block;
            }
                     item = item->next;
        }
    }
}

void add_block_to_node(blockchain_item* node_item, char* block) 
{
    if (!does_block_exist(node_item, block)) 
    {
        block_node* new_block = create_block_node(block);
        new_block->next = node_item->blocks;
        node_item->blocks = new_block;
    }
}

void add_block(blockchain* blockchain, char* block, char* node_id_str, int print_ok) 
{
    if (compare_two_strings(node_id_str, "*") == 0) 
    {
        if (does_block_exist_in_blockchain(blockchain, block)) 
        {
            printf("nok: block already exists\n");
            return;
        }
        
        add_block_to_all_nodes(blockchain, block);
        blockchain->synchronized = 1;
        if (print_ok) {
            printf("OK\n");
        }       
        return;
    }

    int node = string_to_int(node_id_str);

    blockchain_item* node_item = search_node(blockchain, node);

    if (node_item == NULL) {
        printf("nok: node not found\n");
        return;
    }

    if (does_block_exist(node_item, block)) {
        printf("nok: block already exists in the node\n");
        return;
    }

    add_block_to_node(node_item, block);

    if (blockchain->count_of_items > 1) 
    {
        blockchain->synchronized = 0;
    }
    // for (int i = 0; i < BLOCKCHAIN_SIZE; i++) {
    //     blockchain_item* item = blockchain->items[i];
    //     if (item != NULL && item->blocks != NULL && !are_block_lists_equal(item->blocks, node_item->blocks)) {
    //         blockchain->synchronized = 0;
    //         break;
    //     }
    // }

    if (print_ok) {
        printf("OK\n");
    }
}


void sync_two_nodes(blockchain_item* source_node, blockchain_item* target_node) 
{
    block_node* current_block = source_node->blocks;

    while (current_block != NULL) 
    {
        if (!does_block_exist(target_node, current_block->block)) 
        {
            block_node* new_block = create_block_node(current_block->block);
            new_block->next = target_node->blocks;
            target_node->blocks = new_block;
        }

        current_block = current_block->next;
    }
}

void sync_all_nodes(blockchain* blockchain, blockchain_item* node_item) 
{
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) 
    {
        blockchain_item* other_item = blockchain->items[i];
        while (other_item != NULL) 
        {
            if (other_item != node_item) 
            {
                sync_two_nodes(node_item, other_item);
                sync_two_nodes(other_item, node_item);
            }

            other_item = other_item->next;
        }
    }
}

void sync_blockchain(blockchain* blockchain) 
{
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) 
    {
        blockchain_item* item = blockchain->items[i];
        while (item != NULL) {
            sync_all_nodes(blockchain, item);
            item = item->next;
        }
    }
    blockchain->synchronized = 1;
    printf("OK\n");
}

void free_block_nodes(block_node* block) 
{
    while (block != NULL) 
    {
        block_node* temp_block = block;
        block = block->next;

        free(temp_block->block); 
        free(temp_block);        
    }
}

void free_blockchain_item(blockchain_item* item) 
{
    if (item != NULL) 
    {
        free_block_nodes(item->blocks); 
        free(item);                    
    }
}

void free_blockchain(blockchain* blockchain) 
{
    if (blockchain != NULL) 
    {
        for (int i = 0; i < BLOCKCHAIN_SIZE; i++) 
        {
            blockchain_item* item = blockchain->items[i];

            while (item != NULL) 
            {
                blockchain_item* temp = item;
                item = item->next;

                free_blockchain_item(temp);
            }
        }

        free(blockchain->items);  
        free(blockchain);         
    }
}

void remove_single_node(blockchain* blockchain, int node) 
{
    int index = node % BLOCKCHAIN_SIZE;
    blockchain_item* current = blockchain->items[index];
    blockchain_item* previous = NULL;

    while (current != NULL) 
    {
        if (current->node == node) 
        {
            if (previous == NULL) 
            {
                blockchain->items[index] = current->next;
            } 
            else 
            {
                previous->next = current->next;
            }

            free_blockchain_item(current);
            blockchain->count_of_items--;
            printf("OK\n");
            return;
        }
        
        previous = current;
        current = current->next;
    }

    printf("nok: node not found\n");
}

void remove_all_nodes(blockchain* blockchain) 
{
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) 
    {
        blockchain_item* item = blockchain->items[i];

        while (item != NULL) 
        {
            blockchain_item* temp = item;
            item = item->next;
            free_blockchain_item(temp);
        }

        blockchain->items[i] = NULL;
    }

    blockchain->count_of_items = 0;
    printf("OK\n");
}

void remove_nodes(blockchain* blockchain, char* node_id_str) 
{
    if (compare_two_strings(node_id_str, "*") == 0) 
    {
        remove_all_nodes(blockchain);
    } 
    else 
    {
        int node = string_to_int(node_id_str);
        remove_single_node(blockchain, node);
    }
}

void remove_block_from_all_nodes(blockchain *blockchain, char *block) {
  for (int i = 0; i < BLOCKCHAIN_SIZE; i++) {
    blockchain_item *item = blockchain->items[i];
    while (item != NULL) {
      block_node *current = item->blocks;
      block_node *prev = NULL;
      while (current != NULL) {
        if (compare_two_strings(current->block, block) == 0) {
          if (prev == NULL) {
            item->blocks = current->next;
          } else {
            prev->next = current->next;
          }
          free(current->block);
          free(current);
          current = (prev == NULL) ? item->blocks : prev->next;
        } else {
          prev = current;
          current = current->next;
        }
      }
      item = item->next;
    }
  }

  
  if (blockchain->count_of_items > 1) 
    {
        blockchain->synchronized = 0;
    }
//   for (int i = 0; i < BLOCKCHAIN_SIZE; i++) {
//     for (int j = i + 1; j < BLOCKCHAIN_SIZE; j++) {
//       blockchain_item* item1 = blockchain->items[i];
//       blockchain_item* item2 = blockchain->items[j];
//       if (item1 != NULL && item2 != NULL && item1->blocks != NULL && !are_block_lists_equal(item1->blocks, item2->blocks)) {
//         blockchain->synchronized = 0;
//         break;
//       }
//     }
//   }

  printf("OK\n");
}


void remove_block_from_node(blockchain *blockchain, char *bid, int nid) 
{
    blockchain_item *item = search_node(blockchain, nid);

    if (item == NULL) 
    {
        printf("Node not found\n");
        return;
    }

    block_node *current = item->blocks;
    block_node *prev = NULL;
    while (current != NULL) 
    {
        if (compare_two_strings(current->block, bid) == 0) 
        {
            if (prev == NULL) 
            {
                item->blocks = current->next;
            } 
            else 
            {
                prev->next = current->next;
            }

            free(current->block);
            free(current);
            current = (prev == NULL) ? item->blocks : prev->next; 
            break;
        } 
        else 
        {
            prev = current;
            current = current->next;
        }
    }

    blockchain->synchronized = 1;
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) {
        blockchain_item* check_item = blockchain->items[i];
        if (check_item != NULL && check_item->blocks != NULL && !are_block_lists_equal(check_item->blocks, item->blocks)) {
            blockchain->synchronized = 0;
            break;
        }
    }

    printf("OK\n");
}


void write_message(char *message) 
{
    if (write(STDOUT_FILENO, message, get_string_length(message)) == -1) 
    {
        perror("write");
        exit(EXIT_FAILURE);
    }
}

void save_blockchain(blockchain *blockchain, const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        printf("Error opening file for saving blockchain.\n");
        return;
    }

    char buffer[256];
    for (int i = 0; i < BLOCKCHAIN_SIZE; i++) {
        blockchain_item *item = blockchain->items[i];
        while (item != NULL) {
            int bytes_written = snprintf(buffer, sizeof(buffer), "node %d\n", item->node);
            if (bytes_written < 0 || write(fd, buffer, bytes_written) == -1) {
                printf("Error writing node to file.\n");
                close(fd);
                return;
            }

            block_node *block = item->blocks;
            while (block != NULL) {
                bytes_written = snprintf(buffer, sizeof(buffer), "block %s\n", block->block);
                if (bytes_written < 0 || write(fd, buffer, bytes_written) == -1) {
                    printf("Error writing block to file.\n");
                    close(fd);
                    return;
                }
                block = block->next;
            }
            item = item->next;
        }
    }

    close(fd);
}


blockchain *load_blockchain(const char *filename) {
    int fd = open(filename, O_RDONLY);
    blockchain *blockchain = create_blockchain();
    char buffer[256];
    ssize_t bytes_read;
    blockchain_item *current_node = NULL;

    // Initialize a temporary buffer to hold the current line being processed
    char line[256];
    int line_pos = 0;

    while ((bytes_read = read(fd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';

        for (int i = 0; i < bytes_read; i++) {
            if (buffer[i] == '\n') {
                line[line_pos] = '\0';
                line_pos = 0;

                if (starts_with(line, "node ")) {
                    int node = string_to_int(line + 5);
                    add_node(blockchain, node, 0);
                    current_node = search_node(blockchain, node);
                } else if (starts_with(line, "block ")) {
                    if (current_node != NULL) {
                        add_block_to_node(current_node, line + 6);
                    } else {
                        printf("Error: Block found without a current node\n");
                    }
                } else {
                    printf("Unknown line format: %s\n", line);
                }
            } else {
                line[line_pos++] = buffer[i];

                // Safety check to prevent buffer overflow
                if (line_pos >= (int)(sizeof(line) - 1)) {
                    printf("Line too long to process\n");
                    close(fd);
                    return blockchain;
                }
            }
        }
    }

    // If there's any remaining data in the line buffer, process it as a final line
    if (line_pos > 0) {
        line[line_pos] = '\0';
        if (starts_with(line, "node ")) {
            int node = string_to_int(line + 5);
            add_node(blockchain, node, 0);
            current_node = search_node(blockchain, node);
        } else if (starts_with(line, "block ")) {
            if (current_node != NULL) {
                add_block_to_node(current_node, line + 6);
            } else {
                printf("Error: Block found without a current node\n");
            }
        } else {
            printf("Unknown line format: %s\n", line);
        }
    }

    close(fd);
    return blockchain;
}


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
                if (splitted_input[2] != NULL)
                {
                    remove_nodes(blockchain, splitted_input[2]);
                } 
                else 
                {
                    write_message("nok: invalid arguments for remove node\n");
                }
                break;

            case CMD_REMOVE_BLOCK:
                if (splitted_input[1] != NULL) 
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
                sync_blockchain(blockchain);
                break;

            case CMD_EXIT:
                free(input);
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