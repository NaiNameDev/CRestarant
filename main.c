#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

#include <vector.h>
#include <string_vector.h>
#include <supply.h>

char *names[] = {
    "onion", "potato", "flower", "nuts", "orange",
    "spagetti", "sugar", "salad"
};

int main() {
	srand(time(0));
	load_supplies_data();

	time_t crtm = time(0);
	for (int i = 0; i < (rand() % 5) + 1; i++) {
		vector_product_t products = malloc_vector_product_t(0);
		
		for (int j = 0; j < (rand() % 10) + 1; j++) {
			push_back_vector_product_t(&products, (product_t){from_c_string(names[rand() % (sizeof(names) / sizeof(names[0]))]), 0, (rand() % 10000) / 1000.0, crtm + ((rand() % 200000) - 50000)});
		}
		
		supply_t test = (supply_t){products, 0, time(0) - ((rand() % 200000) + 20000)};
		register_supply(test);
	}

	print_global_statistics();
	printf("\n");
	print_all_supplies();
	
	exit_programm();
}
