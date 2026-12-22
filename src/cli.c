#include <cli.h>

vector_string commands_names_list;
vector_cli_command_t commands_list;
int should_exit = 0;

void add_command(cli_command_t com, string alias) {
	push_back_vector_cli_command_t(&commands_list, com);
	push_back_vector_string(&commands_names_list, alias);
}

vector_string tokenize(string str) {
	vector_string splited = malloc_vector_string(0);
	string tmp_str = malloc_string(0);
	for (size_t i = 0; i < str.size; i++) {
		if (str.arr[i] != ' ') {
			push_back_string(&tmp_str, str.arr[i]);
			continue;
		}
		if (tmp_str.size > 0) {
			push_back_vector_string(&splited, tmp_str);
			tmp_str = malloc_string(0);
		}
	}
	if (tmp_str.size > 0) {
		push_back_vector_string(&splited, tmp_str);
	}
	
	return splited;
}

void cli_loop() {
	while(!should_exit) {
		printf("RESTARANT-CLI $ ");
		string input = malloc_string(0);

		int ch;
		while ((ch = getchar()) != '\n') {
			push_back_string(&input, ch);
		}
		clear_expired();

		if (input.arr[0] == '\0') {
			free_string(&input);
			continue;
		}
		
		vector_string splited_command = tokenize(input);
		
		if (strcmp(splited_command.arr[0].arr, "exit") == 0) {
			for (size_t i = 0; i < splited_command.size; i++) {
				free_string(&splited_command.arr[i]);
			}
			free_vector_string(&splited_command);
			free_string(&input);
			
			break;
		}
		if (strcmp(splited_command.arr[0].arr, "help") == 0) {
			printf("exit\nhelp\n");
			for (size_t i = 0; i < splited_command.size; i++) {
				free_string(&splited_command.arr[i]);
			}
			free_vector_string(&splited_command);
			free_string(&input);

			for (size_t i = 0; i < commands_names_list.size; i++) {
				printf("%s\n", commands_names_list.arr[i].arr);
			}
			continue;
		}
		
		size_t i;
		for (i = 0; i < commands_list.size; i++) {
			if (strcmp(splited_command.arr[0].arr, commands_names_list.arr[i].arr) == 0) {
				commands_list.arr[i](splited_command);
				break;
			}
		}
		if (i == commands_list.size) printf("invalid command: %s\n", splited_command.arr[0].arr);

		for (i = 0; i < splited_command.size; i++) {
			free_string(&splited_command.arr[i]);
		}
		free_vector_string(&splited_command);
		free_string(&input);
	}
}

void free_cli() {
	for (size_t i = 0; i < commands_names_list.size; i++) {
		free_string(&commands_names_list.arr[i]);
	}

	free_vector_string(&commands_names_list);
	free_vector_cli_command_t(&commands_list);
}
