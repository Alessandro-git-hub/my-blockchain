#include <stdio.h>
#include <stdlib.h>

#include "my_blockchain.h"
#include "block_list_helpers.h"
#include "string_functions.h"


void add_block_to_all_nodes(blockchain* blockchain, char* block) 
{
    blockchain_item* item = blockchain->head;

    while (item != NULL) 
    {
        if (!does_block_exist(item->blocks, block)) 
        {
            block_node* new_block = create_block_node(block);
            new_block->next = item->blocks;
            item->blocks = new_block;
        }

        item = item->next;
    }
}

void add_block_to_node(blockchain_item* node_item, char* block) 
{
    if (!does_block_exist(node_item->blocks, block)) 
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
            printf("nok: this block already exists\n");
            return;
        }
        
        add_block_to_all_nodes(blockchain, block);
        
        if(blockchain->head->blocks != NULL){
            blockchain->synchronized = 1;
        }

        if (print_ok) 
        {
            printf("OK\n");
        }  
             
        return;
    }

    int node = string_to_int(node_id_str);

    blockchain_item* node_item = search_node(blockchain, node);

    if (node_item == NULL) {
        printf("nok: node doesn't exist\n");
        return;
    }

    if (does_block_exist(node_item->blocks, block)) {
        printf("nok: this block already exists\n");
        return;
    }

    add_block_to_node(node_item, block);

    if (blockchain->count_of_items > 1) 
    {
        blockchain->synchronized = 0;
    }

    if (print_ok) {
        printf("OK\n");
    }
}

void remove_block_from_node(blockchain *blockchain, char *bid, int nid) {
    if (blockchain == NULL || blockchain->head == NULL) {
        printf("nok: blockchain is empty or uninitialized\n");
        return;
    }

    blockchain_item *item = search_node(blockchain, nid);

    if (item == NULL) {
        printf("nok: node doesn't exist\n");
        return;
    }

    if (!does_block_exist_in_blockchain(blockchain, bid)) {
        printf("nok: block doesn't exist\n");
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
            break;
        } 
        else 
        {
            prev = current;
            current = current->next;
        }
    }

    if (blockchain->count_of_items > 1 && blockchain->head->blocks != NULL) {
        blockchain->synchronized = 0;
    } else {
        blockchain->synchronized = 1;
    }

    printf("OK\n");
}