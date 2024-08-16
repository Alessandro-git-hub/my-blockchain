#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_string_length(char* param_1)
{
    int i = 0;

    while(param_1[i] != '\0')
    {
        i++;
    }
    
    return i;
}

void copy_string(char *param_1, char *param_2) 
{
    for (int i = 0; param_2[i] != '\0'; i++) 
    {
        param_1[i] = param_2[i];
    }

    param_1[get_string_length(param_2)] = '\0';
}

void combine_two_strings(char *param_1, char *param_2) 
{
    int length = get_string_length(param_1);
    copy_string(param_1 + length, param_2);
}

char* create_file_path(char* base_path, char* entry_name) 
{
    int base_path_length = get_string_length(base_path);
    int entry_name_length = get_string_length(entry_name);
    
    char *file_path = malloc(base_path_length + entry_name_length + 2);

    if (file_path == NULL) 
    {
        printf("Error: Failed to allocate memory for file path.\n");
        return NULL;
    }

    copy_string(file_path, base_path);
    
    combine_two_strings(file_path, "/");

    combine_two_strings(file_path, entry_name);

    return file_path;
}

void remove__newline(char* string) 
{
    int length = get_string_length(string);

    if (length > 0 && string[length - 1] == '\n') 
    {
        string[length - 1] = '\0';
    }
}

int compare_two_strings(char *param_1, const char *param_2) 
{
    int i = 0;
    while (param_1[i] != '\0' && param_2[i] != '\0') 
    {
        if (param_1[i] != param_2[i]) 
        {
            return param_1[i] - param_2[i];
        }

        i++;
    }

    return param_1[i] - param_2[i];
}

int string_to_int(char* string) 
{
    int result = 0;

    for (int i = 0; string[i] >= '0' && string[i] <= '9'; i++) 
    {
        result = result * 10 + (string[i] - '0');
    }

    return result;
}

char* split_string_by_delimeter(char* input, char delimiter) {
    static char* current_position = NULL;

    if (input != NULL) 
    {
        current_position = input;
    }

    if (current_position == NULL || *current_position == '\0') 
    {
        return NULL;
    }

    char* token = current_position;

    for (int i = 0; current_position[i] != '\0'; i++) 
    {
        if (current_position[i] == delimiter) 
        {
            current_position[i] = '\0';
            current_position += i + 1;
            return token;
        }
    }

    current_position += get_string_length(current_position);
    return token;
}

int count_words(char* string, char delimiter) 
{
    int count = 0;
    int is_end_of_word = 0;

    for (int i = 0; string[i] != '\0'; i++) 
    {
        if (string[i] == delimiter) 
        {
            is_end_of_word = 0;
        } 
        else 
        {
            if (is_end_of_word == 0) 
            {
                is_end_of_word = 1;
                count++;
            }
        }
    }

    return count;
}

char** split_string(char* string) 
{
    int count_of_words = count_words(string, ' ');
    char** words = (char**)malloc((count_of_words + 1) * sizeof(char*));
    char* token = split_string_by_delimeter(string, ' ');

    for(int i = 0; i < count_of_words && token != NULL; i++)
    {
        int token_length = get_string_length(token);

        words[i] = (char*)malloc((token_length + 1) * sizeof(char*));
        copy_string(words[i], token);

        token = split_string_by_delimeter(NULL, ' ');
    }

    words[count_of_words] = NULL;

    /*for(int i = 0; i <= count_of_words; i++)
    {
        printf("Printing word %d: %s\n", i, words[i]);
    }*/

    return words;
}

int starts_with(const char *str, const char *prefix) {
  while (*prefix) {
    if (*str++ != *prefix++) {
      return 0;
    }
  }
  return 1;
}