#include <stdlib.h>

#include "string_functions.h"
#include "my_blockchain.h"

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
    new_blockchain->head = NULL;
    new_blockchain->count_of_items = 0;
    new_blockchain->synchronized = 1;
    return new_blockchain;
}