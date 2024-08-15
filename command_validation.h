#ifndef command_validation_h
#define command_validation_h

#define CMD_INVALID         0
#define CMD_ADD_NODE        1
#define CMD_ADD_BLOCK       2
#define CMD_REMOVE_NODE     3
#define CMD_REMOVE_BLOCK    4
#define CMD_LIST            5
#define CMD_LIST_DETAILED   6
#define CMD_SYNC_BLOCKCHAIN 7
#define CMD_EXIT            8

int validate_command(char **input);

#endif