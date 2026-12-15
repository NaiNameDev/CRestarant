#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <limits.h>

#include <vector.h>
#include <string_vector.h>
#include <hash_table.h>
#include <supply.h>

#include <cli.h>

DEFINE_HASH_TABLE_TYPE(int);

char *names[] = {
    "onion", "potato", "flour", "nuts", "orange", "sugar", "salad"
};

void print_stats(vector_string args) {
	print_global_statistics();
}
void print_supplies(vector_string args) {
	print_all_supplies();
}
void print_supply_id(vector_string args) {
	if (args.size < 2) {
		printf("type id after this command!\n");
		return;
	}

    char *end;

    errno = 0;
    long val = strtol(args.arr[1].arr, &end, 10);

    if (end == args.arr[1].arr) {
        printf("INFO: invalid id\n");
		return;
    }
	else if (errno == ERANGE && (val == LONG_MAX || val == LONG_MIN)) {
        printf("INFO: number is too big\n");
		return;
    }
	else if (errno != 0) {
        fprintf(stderr, "ERR: idk what just happend errnoid:%d\n", errno);
		return;
    }

	print_supply_id_statistics(val);
}

int main() {
	srand(time(0));
	
	time_t crtm = time(0);
	for (int i = 0; i < (rand() % 5) + 1; i++) {
		vector_product_t products = malloc_vector_product_t(0);
		
		for (int j = 0; j < (rand() % 10) + 1; j++) {
			push_back_vector_product_t(&products, (product_t){from_c_string(names[rand() % (sizeof(names) / sizeof(names[0]))]), 0, (rand() % 10000) / 1000.0, crtm + ((rand() % 200000) - 50000)});
		}
		
		supply_t test = (supply_t){products, 0, time(0) - ((rand() % 200000) + 20000)};
		register_supply(test);
	}

	add_command(print_stats, from_c_string("stats"));
	add_command(print_supplies, from_c_string("allsup"));
	add_command(print_supply_id, from_c_string("idsup"));
	
	cli_loop();
	
	// 128 byte leak here :3
	free_cli();
	
	free_data();
}
