#ifndef CLI
#define CLI

#include <supply.h>

typedef void (*cli_command_t)(vector_string args);

DEFINE_VECTOR_TYPE(cli_command_t);

extern vector_string commands_names_list;
extern vector_cli_command_t commands_list;

void add_command(cli_command_t com, string alias);

extern int should_exit;
void cli_loop();

void free_cli();

#endif
