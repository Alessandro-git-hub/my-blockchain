#ifndef MY_BLOCKCHAIN_H
#define MY_BLOCKCHAIN_H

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

// Block-related functions
block_node* create_block_node(char* block);
void add_block(blockchain* blockchain, char* block, char* node_id_str, int print_ok);
void add_block_to_node(blockchain_item* node_item, char* block);
void remove_block_from_node(blockchain *blockchain, char *bid, int nid);

// Node-related functions
blockchain_item* create_blockchain_item(int node);
blockchain_item* search_node(blockchain* blockchain, int node);
void add_node(blockchain* blockchain, int node_id, int print_ok);
void list_nodes(blockchain* blockchain, int show_blocks);
void remove_nodes(blockchain* blockchain, char* node_id_str);

// Blockchain-related functions
blockchain* create_blockchain();
void sync_all_nodes(blockchain* blockchain);
void free_blockchain_item(blockchain_item* item);
void free_blockchain(blockchain* blockchain);
void save_blockchain(blockchain *blockchain, const char *filename);
blockchain* load_blockchain(const char *filename);

// Utility functions
void print_status(int synchronized, int count_of_items);
void handle_command(blockchain *blockchain, char **splitted_input, int cmd_status);
void handle_exit(blockchain *blockchain, const char *file_name, char *input, char **splitted_input);
void clean_up(char *input, char **splitted_input);

#endif
