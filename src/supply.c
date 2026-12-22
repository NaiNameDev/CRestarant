#include <supply.h>

vector_range_t products_binded_ids;
vector_product_ptr_t registered_products;

vector_range_t supplies_binded_ids;
vector_supply_ptr_t registered_supplies;

void init_datastorage() {
	products_binded_ids = malloc_vector_range_t(0);
	registered_products = malloc_vector_product_ptr_t(0);
	
	supplies_binded_ids = malloc_vector_range_t(0);
	registered_supplies = malloc_vector_supply_ptr_t(0);
}

product_t* get_product_by_id(size_t id) {
	for (size_t i = 0; i < registered_products.size; i++) {
		if (registered_products.arr[i]->id == id) return registered_products.arr[i];
	}
	
	return NULL;
}
supply_t* get_supply_by_id(size_t id) {
	for (size_t i = 0; i < registered_supplies.size; i++) {
		if (registered_supplies.arr[i]->id == id) return registered_supplies.arr[i];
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
	print_product_info(*prod_ptr);
}
product_t* register_product(string name, float weight_kg, time_t expiry) {
	product_t* prod = malloc(sizeof(product_t));
	*prod = (product_t){name, get_range_free_id(&products_binded_ids), weight_kg, expiry, malloc_vector_holder_t(0)};
	if (!bind_range_id(&products_binded_ids, prod->id)) {
		fprintf(stderr, "CRIT ERR: cant find free ID for product, exiting!\n"); // idk how this have to happend
		exit(EXIT_FAILURE);
	}

	/*float* table_ptr = get_hash_table_ptr_float(product_weight_counter, name);
	if (table_ptr != NULL) {
		(*table_ptr) += weight_kg;
	}
	else {
		insert_hash_table_float(&product_weight_counter, name, weight_kg);
	}*/
	
	push_back_vector_product_ptr_t(&registered_products, prod);
	return prod;
}

supply_t* register_supply(time_t delivery_date) {
	supply_t* sup = malloc(sizeof(supply_t));
	*sup = (supply_t){malloc_vector_product_ptr_t(0), get_range_free_id(&supplies_binded_ids), delivery_date};
	if (!bind_range_id(&supplies_binded_ids, sup->id)) {
		fprintf(stderr, "CRIT ERR: cant find free ID for supply, exiting!\n"); // you need to have 4294967295 of ts to get this lmao
		exit(EXIT_FAILURE);
	}

	push_back_vector_supply_ptr_t(&registered_supplies, sup);
	return sup;
}

// IT SHOULD BE PTR THAT NEVER MOVES IN MEMORY (or u get ub, segfault or so)!!!!!!!!!
void link_vector_to_product(product_t* prod, vector_product_ptr_t* vec) {
	push_back_vector_holder_t(&prod->holders, vec);
}
void link_product_to_supply(product_t* prod, supply_t* sup) {
	link_vector_to_product(prod, &sup->products);
	push_back_vector_product_ptr_t(&sup->products, prod);
}

int kill_supply_by_id(uint32_t id) {
	
}
int kill_product_by_id(uint32_t id) {
	
}

float get_global_weight(string name) {
	return 0.0f;//get_hash_table_float(product_weight_counter, name);
}

void print_global_statistics() {
	/*vector_string unique_product_names = get_all_names_float(product_weight_counter);

	for (size_t i = 0; i < unique_product_names.size; i++) {
		printf("%s: %fKG\n", unique_product_names.arr[i].arr, get_global_weight(unique_product_names.arr[i]));
	}

	free_vector_string(&unique_product_names);*/
	printf("pass!! XD\n");
}
void print_supply_statistics(supply_t sup) {
	time_t now = time(0);
	string human_time = unix_time_to_string(now - sup.delivery_date);
	printf("[SUPPLY INFO: id %u,\t arrived %s AGO]\n", sup.id, human_time.arr);
	free_string(&human_time);
	
	for (int i = 0; i < sup.products.size; i++) {
		if (sup.products.arr[i] != NULL) {
			printf("\t");
			print_product_info(*sup.products.arr[i]);
		}
	}
}
void print_supply_statistics_by_id(uint32_t id) {
	time_t now = time(0);
	supply_t* sup = get_supply_by_id(id);

	if (sup != NULL) {
		print_supply_statistics(*sup);
	}
	else printf("INFO: no such supply id %u\n", id);
}
void print_all_supplies() {
	for (int i = 0; i < registered_supplies.size; i++) {
		print_supply_statistics(*registered_supplies.arr[i]);
	}
}

void free_data() {
	free_vector_range_t(&products_binded_ids);
	for (size_t i = 0; i < registered_products.size; i++) {
		free_string(&registered_products.arr[i]->name);
		free_vector_holder_t(&registered_products.arr[i]->holders);
		free(registered_products.arr[i]);
	}
	free_vector_product_ptr_t(&registered_products);

	free_vector_range_t(&supplies_binded_ids);
	for (size_t i = 0; i < registered_supplies.size; i++) {
		free_vector_product_ptr_t(&registered_supplies.arr[i]->products);
		free(registered_supplies.arr[i]);
	}
	free_vector_supply_ptr_t(&registered_supplies);
}
