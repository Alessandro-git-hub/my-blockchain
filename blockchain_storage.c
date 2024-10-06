#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include "my_blockchain.h"
#include "string_functions.h"

void write_synchronization_state(blockchain *blockchain, int fd) {
    char* sync_state = blockchain->synchronized ? "synchronized 1\n" : "synchronized 0\n";
    if (write(fd, sync_state, get_string_length(sync_state)) == -1) {
        printf("nok: error writing synchronized state to file.\n");
    }
}

void write_node(int node, int fd) {
    char node_line[256];
    char *node_as_string = int_to_string(node);

    copy_string(node_line, "node ");

    combine_two_strings(node_line, node_as_string);
    combine_two_strings(node_line, "\n");

    if (write(fd, node_line, get_string_length(node_line)) == -1) {
        printf("nok: error writing node to file.\n");
    }

    free(node_as_string);
}

void write_block(char *block, int fd) {
    char block_line[256];
    copy_string(block_line, "block ");

    combine_two_strings(block_line, block);
    combine_two_strings(block_line, "\n");

    if (write(fd, block_line, get_string_length(block_line)) == -1) {
        printf("nok: error writing block to file.\n");
    }
}

void save_blockchain(blockchain *blockchain, const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        printf("nok: error opening file for saving blockchain.\n");
        return;
    }

    blockchain_item *item = blockchain->head;

    while (item != NULL) {
        write_node(item->node, fd);

        block_node *block = item->blocks;
        while (block != NULL) {
            write_block(block->block, fd);
            block = block->next;
        }

        item = item->next;
    }

    write_synchronization_state(blockchain, fd);
    close(fd);
}

blockchain *load_blockchain(const char *filename) {
    int fd = open(filename, O_RDONLY);
    blockchain *blockchain = create_blockchain();
    char buffer[256];
    ssize_t bytes_read;
    blockchain_item *current_node = NULL;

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
                } else if (starts_with(line, "synchronized ")) {
                    blockchain->synchronized = string_to_int(line + 13);
                } else {
                    printf("Unknown line format: %s\n", line);
                }
            } else {
                line[line_pos++] = buffer[i];


                if (line_pos >= (int)(sizeof(line) - 1)) {
                    printf("Line too long to process\n");
                    close(fd);
                    return blockchain;
                }
            }
        }
    }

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
        } 
        else if (starts_with(line, "synchronized ")) {
            blockchain->synchronized = string_to_int(line + 13);
        }else {
            printf("Unknown line format: %s\n", line);
        }
    }

    close(fd);
    return blockchain;
}