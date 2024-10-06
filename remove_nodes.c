#include <stdio.h>

#include "my_blockchain.h"
#include "block_list_helpers.h"
#include "string_functions.h"


void remove_single_node(blockchain* blockchain, int node) 
{
    if (blockchain == NULL) 
    {
        printf("nok: no blockchain found\n");
        return;
    }

    blockchain_item* current = blockchain->head;
    blockchain_item* previous = NULL;

    while (current != NULL) 
    {
        if (current->node == node)
        {
            if (previous == NULL)
            {
                blockchain->head = current->next;
            } 
            else
            {
                previous->next = current->next;
            }

            free_blockchain_item(current);
            blockchain->count_of_items--;
            printf("OK\n");
            return;
        }
        
        previous = current;
        current = current->next;
    }

    printf("nok: node doesn't exist\n");
}

void remove_all_nodes(blockchain* blockchain) 
{
    if (blockchain == NULL) 
    {
        printf("nok: no blockchain found\n");
        return;
    }

    blockchain_item* current = blockchain->head;
    while (current != NULL) 
    {
        blockchain_item* temp = current;
        current = current->next;
        free_blockchain_item(temp);
    }

    blockchain->head = NULL; 
    blockchain->count_of_items = 0;
    printf("OK\n");
}

void remove_nodes(blockchain* blockchain, char* node_id_str) 
{
    if (blockchain == NULL || blockchain->head == NULL) {
    printf("nok: blockchain is empty or uninitialized\n");
    return;
    }

    if (compare_two_strings(node_id_str, "*") == 0) 
    {
        remove_all_nodes(blockchain);
    } 
    else 
    {
        int node = string_to_int(node_id_str);
        remove_single_node(blockchain, node);
    }

    if(blockchain->count_of_items <= 1){
        blockchain->synchronized = 1;
    }
}