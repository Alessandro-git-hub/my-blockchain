#ifndef my_readline_h
#define my_readline_h

extern int READLINE_READ_SIZE;

typedef struct s_readline_state 
{
    char *content;
    int file_descriptor;
    int size;
    int index;
    int end_of_file;
} readline_state;

extern readline_state state;

char* my_readline(int file_descriptor);

#endif