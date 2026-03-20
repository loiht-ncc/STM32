


#include "cli_cmd_table.h"
#include "cli_types.h"
#include "getTemp_ci.h"
#include "setTemp_ci.h"
#include "setEffectLed_ci.h"
const cli_cmd_info_t cmd_info_getTemp = 
{
	getTemp, 
	"get temp from LM35",
};
const cli_cmd_info_t cmd_info_setTempMax = 
{
	setTempMax, 
	"get temp from LM35",
};
const cli_cmd_info_t cmd_info_setTempMin = 
{
	setTempMin, 
	"get temp from LM35",
};
const cli_cmd_info_t cmd_info_setEffectLed = 
{
	setEffectLed, 
	"set effect led",
};
const cli_cmd_entry_t cmd_entry_table[] =
{
  {"getTemp",&cmd_info_getTemp},
	{"setTempMax",&cmd_info_setTempMax},
	{"setTempMin",&cmd_info_setTempMin},
	{"setEffectLed",&cmd_info_setEffectLed},
	{NULL , NULL},
};