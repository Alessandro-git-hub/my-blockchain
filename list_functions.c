#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

#include "my_blockchain.h"

int compare_lexicographically(char *param_1, char *param_2) 
{
    for (int i = 0; param_1[i] || param_2[i]; i++) 
    {
        if (param_1[i] != param_2[i]) 
        {
            return (param_1[i] - param_2[i]);
        }
    }

    return 0;
}

block_node *sort_list(block_node* head, block_node* new_node) 
{
    if (head == NULL || compare_lexicographically(new_node->block, head->block) < 0) 
    {
        new_node->next = head;
        return new_node;
    }

    block_node* current = head;
    while (current->next != NULL && compare_lexicographically(current->next->block, new_node->block) < 0) 
    {
        current = current->next;
    }
    
    new_node->next = current->next;
    current->next = new_node;

    return head;
}