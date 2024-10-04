#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "string_functions.h"
#include "command_validation.h"

int is_number(char *string) 
{
    while (*string) 
    {
        if (!isdigit(*string)) 
        {
            return 0;
        }

        string++;
    }

    return 1;
}

int validate_node_command(char **splitted_string) 
{
    if (splitted_string[2] == NULL || splitted_string[3] != NULL) 
    {
        return CMD_INVALID;
    }

    return is_number(splitted_string[2]) ? CMD_ADD_NODE : CMD_INVALID;
}

int validate_block_command(char **splitted_string) 
{
    if (splitted_string[2] == NULL || splitted_string[3] == NULL || splitted_string[4] != NULL)
    {
        return CMD_INVALID;
    }

    for (int i = 2; splitted_string[i] != NULL; i++) 
    {
        if (!is_number(splitted_string[i]) && compare_two_strings(splitted_string[i], "*") != 0) 
        {
            return CMD_INVALID;
        }
    }

    return CMD_ADD_BLOCK;
}


int validate_add_command(char **splitted_string) 
{
    if (splitted_string == NULL || splitted_string[1] == NULL) 
    {
        return CMD_INVALID;
    }

    if (compare_two_strings(splitted_string[1], "node") == 0) 
    {
        return validate_node_command(splitted_string);
    }

    if (compare_two_strings(splitted_string[1], "block") == 0) 
    {
        return validate_block_command(splitted_string);
    }

    return CMD_INVALID;
}


int validate_rm_node_command(char **splitted_string) 
{
    if (splitted_string[2] == NULL || splitted_string[3] != NULL) 
    {
        return CMD_INVALID;
    }

    for (int i = 2; splitted_string[i] != NULL; i++) 
    {
        if (!is_number(splitted_string[i]) && compare_two_strings(splitted_string[i], "*") != 0) 
        {
            return CMD_INVALID;
        }
    }

    return CMD_REMOVE_NODE;
}

int validate_rm_block_command(char **splitted_string) 
{
    if (splitted_string[2] == NULL || splitted_string[3] == NULL || splitted_string[4] != NULL) 
    {
        return CMD_INVALID;
    }

    for (int i = 2; splitted_string[i] != NULL; i++) 
    {
        if (!is_number(splitted_string[i])) 
        {
            return CMD_INVALID;
        }
    }

    return CMD_REMOVE_BLOCK;
}


int validate_rm_command(char **splitted_string) 
{
    if (splitted_string == NULL || splitted_string[1] == NULL) 
    {
        return CMD_INVALID;
    }

    if (compare_two_strings(splitted_string[1], "node") == 0) 
    {
        return validate_rm_node_command(splitted_string);
    }

    if (compare_two_strings(splitted_string[1], "block") == 0) 
    {
        return validate_rm_block_command(splitted_string);
    }

    return CMD_INVALID;
}

int validate_ls_command(char **splitted_string) 
{
    if (splitted_string == NULL || splitted_string[0] == NULL) 
    {
        return CMD_INVALID;
    }
    
    if (compare_two_strings(splitted_string[0], "ls") != 0) 
    {
        return CMD_INVALID;
    }

    if (splitted_string[1] != NULL && compare_two_strings(splitted_string[1], "-l") == 0) 
    {
        return CMD_LIST_DETAILED;
    }

    return CMD_LIST;
}

int validate_command(char **splitted_string) 
{
    if (splitted_string == NULL || splitted_string[0] == NULL) 
    {
        return CMD_INVALID;
    }
    else if (compare_two_strings(splitted_string[0], "add") == 0) 
    {
        return validate_add_command(splitted_string);
    } 
    else if (compare_two_strings(splitted_string[0], "rm") == 0) 
    {
        return validate_rm_command(splitted_string);
    } 
    else if (compare_two_strings(splitted_string[0], "ls") == 0) 
    {
        return validate_ls_command(splitted_string);
    } 
    else if (compare_two_strings(splitted_string[0], "sync") == 0) 
    {
        return CMD_SYNC_BLOCKCHAIN;
    } 
    else if (compare_two_strings(splitted_string[0], "quit") == 0) 
    {
        return CMD_EXIT;
    }

    return CMD_INVALID;
}