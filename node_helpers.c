#include <stdio.h>
#include <stdlib.h>

#include "my_blockchain.h"

blockchain_item* search_node(blockchain* blockchain, int node) 
{
    blockchain_item* item = blockchain->head;

    while (item != NULL) 
    {
        if (item->node == node) 
        {
            return item;
        }

        item = item->next;
    }

    return NULL;
}

void add_node(blockchain* blockchain, int node_id, int print_ok) 
{
    blockchain_item* current = blockchain->head;
    while (current != NULL) {
        if (current->node == node_id) {
            if (print_ok) {
                printf("nok: this node already exists\n");
            }

            return;
        }

        current = current->next;
    }

    blockchain_item* new_node = malloc(sizeof(blockchain_item));
    new_node->node = node_id;
    new_node->next = NULL;
    new_node->blocks = NULL;

    if (blockchain->head == NULL) 
    {
        blockchain->head = new_node;
    } 
    else 
    {
        blockchain_item* current = blockchain->head;
        while (current->next != NULL) 
        {
            current = current->next;
        }
        
        current->next = new_node;
    }

    blockchain->count_of_items++;

    if(blockchain->head->blocks != NULL)
    {
        blockchain->synchronized = 0;
    }

    if (print_ok) 
    {
        printf("OK\n");
    }
}

void list_nodes(blockchain* blockchain, int show_blocks) 
{
    if (show_blocks)
    {
        blockchain_item* item = blockchain->head;
        while (item != NULL) 
        {
            if (item->blocks != NULL)
            {
                printf("%d: ", item->node);
                block_node* current_block = item->blocks;
                printf("%s", current_block->block);
                current_block = current_block->next;

                while (current_block != NULL) 
                {
                    printf(", %s", current_block->block);
                    current_block = current_block->next;
                }

                printf("\n");
            }

            item = item->next;
        }


        item = blockchain->head;
        while (item != NULL) 
        {
            if (item->blocks == NULL)
            {
                printf("%d:\n", item->node);
            }

            item = item->next;
        }
    }
    else
    {
        blockchain_item* item = blockchain->head;
        while (item != NULL) 
        {
            printf("%d\n", item->node);
            item = item->next;
        }
    }
}