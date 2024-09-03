#include <stdlib.h>
#include "my_blockchain.h"
#include "block_list_helpers.h"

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
        blockchain_item* item = blockchain->head;

        while (item != NULL) 
        {
            blockchain_item* temp = item;
            item = item->next;

            free_blockchain_item(temp);
        }

        free(blockchain);
    }
}