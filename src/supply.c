#include <supply.h>

vector_range_t supplies_binded_ids;
vector_range_t products_binded_ids;
vector_string unique_product_names;
vector_supply_t registered_supplies;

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

		if (unique_product_names.size == 0) push_back_vector_string(&unique_product_names, sup.products.arr[i].name);
		
		size_t j = 0;
		for (j = 0; j < unique_product_names.size; j++) {
			if (strcmp(unique_product_names.arr[j].arr, sup.products.arr[i].name.arr) == 0) break;
		}
		
		if (j == unique_product_names.size) push_back_vector_string(&unique_product_names, sup.products.arr[i].name);
	}
	
	push_back_vector_supply_t(&registered_supplies, sup);
}

float calc_global_weight(const char* name) {
	float ret = 0.0f;

	for (size_t i = 0; i < registered_supplies.size; i++) {
		const vector_product_t cur_pr = registered_supplies.arr[i].products;
		
		for (size_t j = 0; j < cur_pr.size; j++) {
			if (strcmp(cur_pr.arr[j].name.arr, name) == 0) ret += cur_pr.arr[j].weight_kg;
		}
	}

	return ret;
}

void print_global_statistics() {
	for (size_t i = 0; i < unique_product_names.size; i++) {
		printf("%s: %fKG\n", unique_product_names.arr[i].arr, calc_global_weight(unique_product_names.arr[i].arr));
	}
}
void print_supply_id_statistics(uint32_t id) {
	time_t now = time(0);
	
	for (size_t i = 0; i < registered_supplies.size; i++) {
		if (registered_supplies.arr[i].id == id) {
			string human_time = unix_time_to_string(now - registered_supplies.arr[i].delivery_date);
			printf("[SUPPLY INFO: id %u,\t arrived %s AGO]\n", registered_supplies.arr[i].id, human_time.arr);
			free_string(&human_time);
			
			for (int j = 0; j < registered_supplies.arr[i].products.size; j++) {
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

	free_vector_string(&unique_product_names);
	free_vector_supply_t(&registered_supplies);

	free_vector_range_t(&supplies_binded_ids);
	free_vector_range_t(&products_binded_ids);
}
