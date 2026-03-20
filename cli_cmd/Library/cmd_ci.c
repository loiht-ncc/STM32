#include "cmd_ci.h"
#include "string.h"
#include "response.h"
#include "cli_types.h"
extern const cli_cmd_entry_t cmd_entry_table[];
const cli_cmd_info_t* find_cmd_info(char *cmd)
{
	const cli_cmd_entry_t *cmd_entry = cmd_entry_table;
	while(cmd_entry->cmd_info != NULL)
	{
		if(strcmp(cmd_entry->name, cmd) == 0)
		{
			return cmd_entry->cmd_info;
		};
		cmd_entry++;
	}
	return NULL;
}
void cmd_exe(char *buffer_uart, uint8_t len)
{
		char argv[10][20]; // 10 hàng argv[n] là hàng n
		uint8_t indx = 0;
		char *pch;
		pch  = strtok(buffer_uart," "); // replace " " == '\0'
		while (pch != NULL)
		{
			strcpy((char *)argv[indx++],pch);
			pch = strtok(NULL, " ");
		}
		
		const cli_cmd_info_t *cmd_info = find_cmd_info(argv[0]);
		if(cmd_info != NULL)
		{
			cmd_info->function(argv,indx);
		}else
		{
			response_print("not found cmd");
		};
		
//		if (strcmp(argv[0], "getTemp") == 0)
//		{
//			getTemp(argv,indx);
//		}else if (strcmp(argv[0], "setTempMax") == 0)
//		{
//			setTempMax(argv,indx);
//		}else if (strcmp(argv[0], "setTempMin") == 0)
//		{
//			setTempMin(argv,indx);
//		}
}
