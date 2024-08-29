#ifndef my_blockchain_h
#define my_blockchain_h

typedef struct block_node 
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
    blockchain_item* head;
    int synchronized;
    int count_of_items;
} blockchain;

block_node* create_block_node(char* block);
blockchain_item* create_blockchain_item(int node);
blockchain* create_blockchain();
void sync_all_nodes(blockchain* blockchain);


#endif