#include <stdlib.h>

#include "string_functions.h"
#include "my_blockchain.h"

int does_block_exist(block_node* blocks, char* block) 
{
    block_node* current = blocks;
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

int does_block_exist_in_blockchain(blockchain* blockchain, char* block) 
{
    blockchain_item* item = blockchain->head;
    while (item != NULL) 
    {
        block_node* current = item->blocks;
        while (current != NULL) 
        {
            if (compare_two_strings(current->block, block) == 0) 
            {
                return 1;
            }

            current = current->next;
        }
        item = item->next;
    }
    return 0;
}

block_node* reverse_block_list(block_node* head) {
    block_node* prev = NULL;
    block_node* current = head;
    block_node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

block_node* copy_block_list(block_node* head) {
    block_node* new_head = NULL;
    block_node* new_tail = NULL;
    while (head != NULL) {
        block_node* new_block = create_block_node(head->block);
        if (new_head == NULL) {
            new_head = new_block;
            new_tail = new_block;
        } else {
            new_tail->next = new_block;
            new_tail = new_block;
        }
        head = head->next;
    }
    return new_head;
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