#ifndef CLI_TYPES_H
#define CLI_TYPES_H
#include <stdint.h>
typedef void (* cli_func_t) (char (*argv)[20], uint8_t arg_num);
typedef struct 
{
	cli_func_t function;
	char *help;
}cli_cmd_info_t;
typedef struct 
{
	const char *name;
	const cli_cmd_info_t *cmd_info;
}cli_cmd_entry_t;


#endif