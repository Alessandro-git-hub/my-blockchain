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
    blockchain_item** items;
    int synchronized;
    int blockchain_size;
    int count_of_items;
} blockchain;

block_node *sort_list(block_node* head, block_node* new_node);
int compare_lexicographically(char *param_1, char *param_2);

#endif