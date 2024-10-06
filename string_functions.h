#ifndef string_functions_h
#define string_functions_h

int get_string_length(char* param_1);
void copy_string(char *param_1, char *param_2);
void combine_two_strings(char *param_1, char *param_2);
char* create_file_path(char* base_path, char* entry_name);
int compare_two_strings(char *param_1, const char *param_2);
int string_to_int(char* string);
char** split_string(char* string);
void remove__newline(char* string);
char *int_to_string(int number);
int starts_with(const char *str, const char *prefix);
char *format_status(int synchronized, int count_of_items);

#endif