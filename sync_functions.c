#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#include "string_functions.h"
#include "my_blockchain.h"
#include "block_list_helpers.h"

block_node* find_all_blocks(blockchain* blockchain) {
    blockchain_item* item = blockchain->head;
    block_node* all_blocks = NULL;
    block_node* last = NULL;

    while (item != NULL) {
        block_node* current_block = item->blocks;
        while (current_block != NULL) {
            if (!does_block_exist(all_blocks, current_block->block)) {
                block_node* new_block = create_block_node(current_block->block);
                if (all_blocks == NULL) {
                    all_blocks = new_block;
                    last = new_block;
                } else {
                    last->next = new_block;
                    last = new_block;
                }
            }
            current_block = current_block->next;
        }
        item = item->next;
    }

    return all_blocks;
}

void sync_all_nodes(blockchain* blockchain) {
    block_node* all_blocks = find_all_blocks(blockchain);
    blockchain_item* item = blockchain->head;

    while (item != NULL) {
        if (item->blocks == NULL) {
            item->blocks = reverse_block_list(copy_block_list(all_blocks));
        } else {
            block_node* block_to_add = all_blocks;
            while (block_to_add != NULL) {
                if (!does_block_exist(item->blocks, block_to_add->block)) {
                    block_node* new_block = create_block_node(block_to_add->block);
                    block_node* last_block = item->blocks;
                    while (last_block->next != NULL) {
                        last_block = last_block->next;
                    }
                    last_block->next = new_block;
                }
                block_to_add = block_to_add->next;
            }
        }
        item = item->next;
    }

    blockchain->synchronized = 1;
    printf("OK\n");

    free_block_nodes(all_blocks);
}