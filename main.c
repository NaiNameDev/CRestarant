#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <limits.h>
#include <errno.h>

#include <vector.h>
#include <string_vector.h>
#include <supply.h>
#include <dish.h>

#include <cli.h>

char *names[] = {
    "onion", "potato", "flour", "nuts", "orange", "sugar", "salad"
};

void make_order(vector_string args) {
	if (args.size < 2) {
		printf("type dishes names after this command!! (separate them with spaces like this: order chips juice)\n");
		return;
	}

	vector_string clone = clone_vector_string(args);
	erase_at_vector_string(&clone, 0);

	if (try_to_create_order_string(clone)) {
		printf("order created\n");
	}
	else {
		printf("cant create order for some reason\n");
	}
	
	free_vector_string(&clone);
}
void print_available_dishes(vector_string args) {
	if (available_dishes.size == 0) {
		printf("no dishes available!!\n");
		return;
	}
	printf("dishes available:\n");
	for(size_t i = 0; i < available_dishes.size; i++) {
		printf("%s\n", available_dishes.arr[i].name.arr);
	}
}
void print_stats(vector_string args) {
	print_global_statistics();
}
void print_recs(vector_string args) {
	print_recomendations();
}
void print_id_product(vector_string args) {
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
	print_product_info_by_id(val);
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

	print_supply_statistics_by_id(val);
}

int main() {
	init_datastorage();
	init_dishstorage();
	srand(time(0));
	
	vector_string chips_nms = malloc_vector_string(0);
	push_back_vector_string(&chips_nms, from_c_string("potato"));
	push_back_vector_string(&chips_nms, from_c_string("flour"));
	vector_float chips_kg = malloc_vector_float(0);
	push_back_vector_float(&chips_kg, 0.12f);
	push_back_vector_float(&chips_kg, 0.01f);
	add_dish_to_menu((dish_t){from_c_string("chips"), chips_nms, chips_kg});
	
	vector_string juice_nms = malloc_vector_string(0);
	push_back_vector_string(&juice_nms, from_c_string("orange"));
	vector_float juice_kg = malloc_vector_float(0);
	push_back_vector_float(&juice_kg, 0.5f);
	add_dish_to_menu((dish_t){from_c_string("juice"), juice_nms, juice_kg});

	add_command(print_stats, from_c_string("stats"));
	add_command(print_recs, from_c_string("rec"));
	add_command(print_available_dishes, from_c_string("ava"));
	add_command(make_order, from_c_string("order"));
	
	add_command(print_id_product, from_c_string("idprod"));
	add_command(print_supplies, from_c_string("allsup"));
	add_command(print_supply_id, from_c_string("idsup"));

	/*time_t crtm = time(0);
	for (int i = 0; i < (1000) + 1; i++) {
		supply_t* temp_sup_ptr = register_supply(time(0) - (rand() % 1000000));
		for (int j = 0; j < rand()%10; j++) {
			product_t* temp_prod_ptr = register_product (
				from_c_string(names[rand() % (sizeof(names) / sizeof(names[0]))]),
				(rand() % 10000) / 1000.0,
				crtm + ((rand() % 300000) - 50000)
			);
			
			link_product_to_supply(temp_prod_ptr, temp_sup_ptr);
		}
	}*/

	supply_t* temp_sup_ptr = register_supply(time(0) - (rand() % 1000000));
	product_t* temp_prod_ptr1 = register_product (
		from_c_string("orange"),
		0.1,
		time(0) + 12312
	);
	product_t* temp_prod_ptr2 = register_product (
		from_c_string("orange"),
		0.1,
		time(0) + 12312
	);
	product_t* temp_prod_ptr3 = register_product (
		from_c_string("orange"),
		1000.0,
		time(0) + 123123
	);
	product_t* temp_prod_ptr4 = register_product (
		from_c_string("orange"),
		1000.0,
		time(0) + 123123
	);
	
	link_product_to_supply(temp_prod_ptr1, temp_sup_ptr);
	link_product_to_supply(temp_prod_ptr2, temp_sup_ptr);
	link_product_to_supply(temp_prod_ptr3, temp_sup_ptr);
	link_product_to_supply(temp_prod_ptr4, temp_sup_ptr);

	update_stop_list();
	cli_loop();

	free_cli();
	free_dish_info();
	free_data();
}
