#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "string_functions.h"
#include "my_blockchain.h"

void write_message(char *message) 
{
    if (write(STDOUT_FILENO, message, get_string_length(message)) == -1) 
    {
        perror("write");
        exit(EXIT_FAILURE);
    }
}