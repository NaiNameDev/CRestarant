#include <supply.h>

vector_range_t supplies_binded_ids;
vector_range_t products_binded_ids;
hash_table_float product_weight_counter;
vector_supply_t registered_supplies;

void init_datastorage() {
	supplies_binded_ids = malloc_vector_range_t(0);
	products_binded_ids = malloc_vector_range_t(0);
	product_weight_counter = init_table_float(0);
	registered_supplies = malloc_vector_supply_t(0);
}

product_t* get_product_by_id(size_t id) {
	for (size_t i = 0; i < registered_supplies.size; i++) {
		for (int j = 0; j < registered_supplies.arr[i].products.size; j++) {
			if (registered_supplies.arr[i].products.arr[j].id == id) return &registered_supplies.arr[i].products.arr[j];
		}
	}
	
	return NULL;
}
supply_t* get_supply_by_id(size_t id) {
	for (size_t i = 0; i < registered_supplies.size; i++) {
		if (registered_supplies.arr[i].id == id) return &registered_supplies.arr[i];
	}
	
	return NULL;
}

void print_product_info(product_t prod) {
	time_t time_left = prod.expiry_time - time(0);
	
	string human_time = unix_time_to_string(time_left);
	if (time_left < 0) {
		free_string(&human_time);
		human_time = from_c_string("EXPIRED!!!");
	}

	printf("%s:\t id %u,\t weight %fKG,\t expiry %s\n", prod.name.arr, prod.id, prod.weight_kg, human_time.arr);
	free_string(&human_time);
}
void print_product_info_by_id(size_t id) {
	product_t* prod_ptr = get_product_by_id(id);
	if (prod_ptr == NULL) {
		printf("INFO: no such id\n");
		return;
	}
	product_t prod = *prod_ptr;
	time_t time_left = prod.expiry_time - time(0);
	
	string human_time = unix_time_to_string(time_left);
	if (time_left < 0) {
		free_string(&human_time);
		human_time = from_c_string("EXPIRED!!!");
	}

	printf("%s:\t id %u,\t weight %fKG,\t expiry %s\n", prod.name.arr, prod.id, prod.weight_kg, human_time.arr);
	free_string(&human_time);
}

void register_supply(supply_t sup) {
	sup.id = get_range_free_id(&supplies_binded_ids);
	if (!bind_range_id(&supplies_binded_ids, sup.id)) {
		fprintf(stderr, "CRIT ERR: cant find free id for supply, exiting!\n");
		exit(EXIT_FAILURE);
	}

	for (size_t i = 0; i < sup.products.size; i++) {
		sup.products.arr[i].id = get_range_free_id(&products_binded_ids);
		if (!bind_range_id(&products_binded_ids, sup.products.arr[i].id)) {
			fprintf(stderr, "CRIT ERR: cant find free id for product, exiting!\n"); // idk how this have to happend
			exit(EXIT_FAILURE);
		}
		
		float* table_ptr = get_hash_table_ptr_float(product_weight_counter, sup.products.arr[i].name);
		if (table_ptr != NULL) {
			(*table_ptr) += sup.products.arr[i].weight_kg;
		}
		else {
			insert_hash_table_float(&product_weight_counter, sup.products.arr[i].name, sup.products.arr[i].weight_kg);
		}
	}
	
	push_back_vector_supply_t(&registered_supplies, sup);
}

float get_global_weight(string name) {
	return get_hash_table_float(product_weight_counter, name);
}

void print_global_statistics() {
	vector_string unique_product_names = get_all_names_float(product_weight_counter);

	for (size_t i = 0; i < unique_product_names.size; i++) {
		printf("%s: %fKG\n", unique_product_names.arr[i].arr, get_global_weight(unique_product_names.arr[i]));
	}

	free_vector_string(&unique_product_names);
}
void print_supply_id_statistics(uint32_t id) {
	time_t now = time(0);
	
	for (size_t i = 0; i < registered_supplies.size; i++) {
		if (registered_supplies.arr[i].id == id) {
			string human_time = unix_time_to_string(now - registered_supplies.arr[i].delivery_date);
			printf("[SUPPLY INFO: id %u,\t arrived %s AGO]\n", registered_supplies.arr[i].id, human_time.arr);
			free_string(&human_time);
			
			for (int j = 0; j < registered_supplies.arr[i].products.size; j++) {
				printf("\t");
				print_product_info(registered_supplies.arr[i].products.arr[j]);
			}
			return;
		}
	}
	printf("INFO: no such id %u\n", id);
}
void print_all_supplies() {
	for (int i = 0; i < registered_supplies.size; i++) {
		print_supply_id_statistics(i);
	}
}

void free_data() {
	for (size_t i = 0; i < registered_supplies.size; i++) {
		vector_product_t cur_pr = registered_supplies.arr[i].products;
		
		for (size_t j = 0; j < cur_pr.size; j++) {
			free_string(&cur_pr.arr[j].name);
		}

		free_vector_product_t(&cur_pr);
	}

	free_hash_table_float(&product_weight_counter);
	free_vector_supply_t(&registered_supplies);

	free_vector_range_t(&supplies_binded_ids);
	free_vector_range_t(&products_binded_ids);
}
