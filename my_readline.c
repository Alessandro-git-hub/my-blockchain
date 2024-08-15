#include <unistd.h>
#include <stdlib.h>

#include "my_readline.h"
#include "string_functions.h"


int READLINE_READ_SIZE = 1024;

readline_state state = { NULL, -1, 0, 0, 0};

void read_data_into_buffer(int file_descriptor) 
{
    state.size = read(file_descriptor, state.content, READLINE_READ_SIZE);

    if (state.size <= 0) 
    {
        state.end_of_file = 1;
    }

    state.file_descriptor = file_descriptor;
    state.index = 0;
}

char* increase_line_size(char *line, int capacity) 
{
    char *new_line = malloc(capacity * 2);

    if (new_line != NULL)
    {
        for (int i = 0; i < capacity; i++)
        {
            new_line[i] = line[i];
        }

        free(line);
    }

    return new_line;
}

char* check_data_read(int length, char* line) 
{
    if (length == 0) 
    {
        free(line);
        return NULL;
    }

    return line;
}

char* get_line_content(int length, char* line) 
{
    if (state.size <= 0 && length == 0) 
    {
        free(line);
        return NULL;
    }

    return line;
}

int append_character_to_line(char *line, int length) 
{
    char character = state.content[state.index];
    line[length] = character;
    
    state.index += 1;
    length += 1;

    return length;
}

char* resize_line_if_needed(char *line, int length, int *capacity) 
{
    if (length >= *capacity) 
    {
        line = increase_line_size(line, *capacity);
        (*capacity) *= 2;
    }

    return line;
}

char* append_char_and_resize_if_needed(char *line, int length, int *capacity) 
{
    int new_len = append_character_to_line(line, length);
    char* new_line = resize_line_if_needed(line, new_len, capacity);

    return new_line;
}

void add_null_terminator(char* line, int length) 
{
    if (line != NULL) 
    {
        line[length] = '\0';
    }
}

int check_for_loop_termination(char* line)
{
    if (line == NULL) 
    {
        return 0;
    }

    if (state.content[state.index] == '\n')
    {
        state.index++;
        return 0;
    }

    return 1;
}

void init_my_readline() 
{
    if (state.content != NULL)
    {
        free(state.content);
    }

    state.content = malloc(sizeof(char) * (READLINE_READ_SIZE + 1));
    state.size = 0;
    state.index = 0;
    state.file_descriptor = -1;
}

char* my_readline(int file_descriptor) 
{
    if (state.file_descriptor != file_descriptor)
    {
        init_my_readline();
    }

    char *line = malloc(READLINE_READ_SIZE);
    int capacity = READLINE_READ_SIZE;
    int length = 0;

    for(; ; length++) 
    {
        if (state.file_descriptor != file_descriptor|| state.index >= state.size) 
        {
            read_data_into_buffer(file_descriptor);
        }

        if (state.end_of_file)
        {
            if (length == 0)
            {
                free(line);
                return NULL;
            }

            break;
        }

        line = get_line_content(length, line);

        if(line == NULL || !check_for_loop_termination(line))
        {
            break;
        }

        line = append_char_and_resize_if_needed(line, length, &capacity);
    }

    add_null_terminator(line, length);
    return line;
}