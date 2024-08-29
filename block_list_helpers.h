#ifndef block_list_helpers_h
#define block_list_helpers_h

#include "my_blockchain.h"

int does_block_exist(block_node* blocks, char* block);
int does_block_exist_in_blockchain(blockchain* blockchain, char* block);
block_node* reverse_block_list(block_node* head);
block_node* copy_block_list(block_node* head);
void free_block_nodes(block_node* block);

#endif