#include <supply.h>

vector_range_t products_binded_ids;
vector_product_ptr_t registered_products;

vector_range_t supplies_binded_ids;
vector_supply_ptr_t registered_supplies;

hash_table_holder_t sorted_products;

void init_datastorage() {
	products_binded_ids = malloc_vector_range_t(0);
	registered_products = malloc_vector_product_ptr_t(0);
	
	supplies_binded_ids = malloc_vector_range_t(0);
	registered_supplies = malloc_vector_supply_ptr_t(0);

	sorted_products = init_table_holder_t(NULL);
}

// IT SHOULD BE PTR THAT NEVER MOVES IN MEMORY (or u get ub, segfault or so)!!!!!!!!!
void link_vector_to_product(product_t* prod, vector_product_ptr_t* vec) {
	push_back_vector_holder_t(&prod->holders, vec);
}
void link_product_to_supply(product_t* prod, supply_t* sup) {
	link_vector_to_product(prod, &sup->products);
	push_back_vector_product_ptr_t(&sup->products, prod);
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

	printf("%s:\t id %u,\t weight %fKG,\t expiry %s", prod.name.arr, prod.id, prod.weight_kg, human_time.arr);
	if (time_left < UNIX_DAY && time_left >= 0) printf(" CLOSE TO EXPIRY!");
	printf("\n");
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

	vector_product_ptr_t* table_ptr = get_hash_table_holder_t(sorted_products, name);
	if (table_ptr != NULL) {
		for (size_t i = 0; i < table_ptr->size; i++) {
			if (table_ptr->arr[i]->expiry_time >= expiry) {
				insert_at_vector_product_ptr_t(table_ptr, i, prod);
				link_vector_to_product(prod, table_ptr);
				break;
			}
		}
	}
	else {
		vector_product_ptr_t* new = malloc(sizeof(vector_product_ptr_t));
		link_vector_to_product(prod, new);
		*new = malloc_vector_product_ptr_t(0);
		push_back_vector_product_ptr_t(new, prod);
		insert_hash_table_holder_t(&sorted_products, name, new);
	}
	
	push_back_vector_product_ptr_t(&registered_products, prod);
	link_vector_to_product(prod, &registered_products);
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


void kill_supply(supply_t* to_kill) {
	for (size_t i = 0; i < registered_supplies.size; i++) {
		if (registered_supplies.arr[i] == to_kill) {
			erase_at_vector_supply_ptr_t(&registered_supplies, i);
		}
	}
	for (size_t i = 0; i < to_kill->products.size; i++) {
		kill_product(to_kill->products.arr[i]);
	}
	free_vector_product_ptr_t(&to_kill->products);
	free(to_kill);
}
void kill_product(product_t* to_kill) {
	for (size_t i = 0; i < to_kill->holders.size; i++) {
		for (size_t j = 0; j < to_kill->holders.arr[i]->size; j++) {
			if (to_kill->holders.arr[i]->arr[j] == to_kill) {
				erase_at_vector_product_ptr_t(to_kill->holders.arr[i], j);
			}
		}
	}
	free_string(&to_kill->name);
	free_vector_holder_t(&to_kill->holders);
	free(to_kill);
}
void kill_supply_by_id(uint32_t id) {
	supply_t* to_kill = get_supply_by_id(id);
	if (to_kill != NULL) kill_supply(to_kill);
}
void kill_product_by_id(uint32_t id) {
	product_t* to_kill = get_product_by_id(id);
	if (to_kill != NULL) kill_product(to_kill);
}
void clear_expired() {
	time_t now = time(0);
	
	vector_string names = get_all_names_holder_t(sorted_products);
	for(size_t i = 0; i < names.size; i++) {
		holder_t arr = get_hash_table_holder_t(sorted_products, names.arr[i]);
		for (size_t j = 0; j < arr->size; j++) {
			if (arr->arr[j]->expiry_time - now <= 0) kill_product(arr->arr[j]);
			else break;
		}
	}
	free_vector_string(&names);
}

float get_global_weight(string name) {
	float ret = 0.0f;

	vector_product_ptr_t* prods = get_hash_table_holder_t(sorted_products, name);
	if (prods != NULL) {
		for (size_t i = 0; i < prods->size; i++) {
			printf("%ld\n", prods->arr[i]->expiry_time - time(0));
			if (prods->arr[i]->expiry_time - time(0) > 0) ret += prods->arr[i]->weight_kg;
		}
	}
	return ret;
}

void print_recomendations() {
	vector_string names = get_all_names_holder_t(sorted_products);
	time_t now = time(0);

	for (size_t i = 0; i < names.size; i++) {
		float weight = get_global_weight(names.arr[i]);
		if (weight < 20.0f) {
			printf("RECOMEND TO ORDER %s = %fKG: weight < 20.0KG\n", names.arr[i].arr, weight);
			continue;
		}
		size_t close_exp_counter = 0;
		float losed_kg = 0.0f;

		holder_t arr = get_hash_table_holder_t(sorted_products, names.arr[i]);
		for (size_t j = 0; j < arr->size; j++) {
			if (arr->arr[j]->expiry_time - now > 0) {
				if (arr->arr[j]->expiry_time - now < UNIX_DAY) {
					close_exp_counter++;
					losed_kg += arr->arr[j]->weight_kg;
				}
				else break;
			}
		}
		if (weight - losed_kg < 20.0f && close_exp_counter != 0)
			printf("RECOMEND TO ORDER %s = %fKG: tomorrow %fKG of this product will spoil, after which what remains will be %fKG < 20.0KG\n", names.arr[i].arr, weight, losed_kg, weight - losed_kg);
	}

	free_vector_string(&names);
}
void print_global_statistics() {
	vector_string names = get_all_names_holder_t(sorted_products);
	time_t now = time(0);

	for (size_t i = 0; i < names.size; i++) {
		float weight = get_global_weight(names.arr[i]);
		printf("%s: %fKG", names.arr[i].arr, weight);
		
		float exp_weight = 0.0f;
		size_t close_exp_counter = 0;

		holder_t arr = get_hash_table_holder_t(sorted_products, names.arr[i]);
		for (size_t j = 0; j < arr->size; j++) {
			if (arr->arr[j]->expiry_time - now > 0) {
				if (arr->arr[j]->expiry_time - now < UNIX_DAY) {
					close_exp_counter++;
					exp_weight += arr->arr[j]->weight_kg;
				}
				else break;
			}
		}
		if (close_exp_counter != 0) printf(" close expiry date count(less then 1 day): %u with weight of %fKG", close_exp_counter, exp_weight);
		printf("\n");
	}
	free_vector_string(&names);
}
void print_supply_statistics(supply_t sup) {
	time_t now = time(0);
	string human_time = unix_time_to_string(now - sup.delivery_date);
	printf("[SUPPLY INFO: id %u,\t arrived %s AGO]\n", sup.id, human_time.arr);
	free_string(&human_time);
	
	for (size_t i = 0; i < sup.products.size; i++) {
		if (sup.products.arr[i] != NULL) {
			printf("\t");
			print_product_info(*sup.products.arr[i]);
		}
	}
}
void print_supply_statistics_by_id(uint32_t id) {
	supply_t* sup = get_supply_by_id(id);

	if (sup != NULL) {
		print_supply_statistics(*sup);
	}
	else printf("INFO: no such supply id %u\n", id);
}
void print_all_supplies() {
	for (size_t i = 0; i < registered_supplies.size; i++) {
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

	vector_string to_free = get_all_names_holder_t(sorted_products);
	for(size_t i = 0; i < to_free.size; i++) {
		holder_t arr = *get_hash_table_ptr_holder_t(sorted_products, to_free.arr[i]);
		free_vector_product_ptr_t(arr);
		free(arr);
	}

	free_vector_string(&to_free);
	free_hash_table_holder_t(&sorted_products);
}
