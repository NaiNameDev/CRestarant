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
		human_time = from_c_string("EXPIRATION DATE HAS EXPIRED!!!");
	}

	printf("%s: id=%u, weight=%fKG, time to expiry=%s\n", prod.name.arr, prod.id, prod.weight_kg, human_time.arr);
	free_string(&human_time);
}

uint32_t get_range_free_id(vector_range_t* rng) {
	if (rng->size == 0) return 0;
	if (rng->arr[0].start != 0) return 0;
	return rng->arr[0].end + 1;
}
int bind_range_id(vector_range_t* rng, uint32_t id) {
	if (rng->size == 0) {
		push_back_vector_range_t(rng, (range_t){id, id});
		return 1;
	}
	
	// if outside everything
	if (id - rng->arr[rng->size - 1].end == 1) {
		rng->arr[rng->size - 1].end++;
		return 1;
	}
	else if (rng->arr[0].start - id == 1){
		rng->arr[0].start--;
		return 1;
	}
	else if (id > rng->arr[rng->size - 1].end){
		push_back_vector_range_t(rng, (range_t){id, id});
		return 1;
	}
	else if (id < rng->arr[0].start){
		push_forward_vector_range_t(rng, (range_t){id, id});
		return 1;
	}
	else if (rng->size == 1) return 0; // if inside single range

	// if inside range_t hall
	for (size_t i = 0; i < rng->size - 1; i++) {
		if (rng->arr[i].end < id && id < rng->arr[i + 1].start) {
			// if joined to something
			if (id - rng->arr[i].end == 1 && rng->arr[i + 1].start - id == 1) {
				rng->arr[i + 1].start = rng->arr[i].start;
				erase_at_vector_range_t(rng, i);
				return 1; // succes
			}
			else if (id - rng->arr[i].end == 1) {
				rng->arr[i].end++;
				return 1;
			}
			else if (rng->arr[i + 1].start - id == 1) {
				rng->arr[i + 1].start--;
				return 1;
			}
			// if not joined to something
			insert_at_vector_range_t(rng, i+1, (range_t){id, id});
			return 1;
		}
	}

	return 0; // inside something
}
int unbind_range_id(vector_range_t* rng, uint32_t id) {
	if (rng->size == 0) {
		printf("ERR: no data about binded ids, list is empty!!");
		return 0;
	}
	
	for (size_t i = 0; i < rng->size; i++) {
		if (rng->arr[i].end >= id && id >= rng->arr[i].start) {
			// if we find island
			if (rng->arr[i].end == id && id == rng->arr[i].start) {
				erase_at_vector_range_t(rng, i);
				return 1; // succes
			}
			// bites form sides
			else if (rng->arr[i].end == id) {
				rng->arr[i].end--;
				return 1;
			}
			else if (rng->arr[i].start == id) {
				rng->arr[i].start++;
				return 1;
			}
			// if you deep inside someone MAKE HALL IN HIM!! ahaha
			insert_at_vector_range_t(rng, i + 1, (range_t){id + 1, rng->arr[i].end});
			rng->arr[i].end = id - 1;
			return 1;
		}
	}

	return 0; // index already empty
}

void load_supplies_data() {
	mkdir("./data/", 0755);

	DIR *dir = opendir("./data/");
	if (dir) {
		
	}
	else {
		fprintf(stderr, "CRIT ERR: cant open or create dir \"./data/\", exiting!\n");
		exit(EXIT_FAILURE);
	}
	closedir(dir);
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
	for (size_t i = 0; i < registered_supplies.size; i++) {
		if (registered_supplies.arr[i].id == id) {
			for (int j = 0; j < registered_supplies.arr[i].products.size; j++) {
				print_product_info(registered_supplies.arr[i].products.arr[j]);
			}
			return;
		}
	}
	printf("INFO: no such id %u\n", id);
}
void print_all_supplies() {
	time_t now = time(0);
	for (int i = 0; i < registered_supplies.size; i++) {
		string human_time = unix_time_to_string(now - registered_supplies.arr[i].delivery_date);

		printf("\n[SUPPLY INFO: id=%u, arrived:%s AGO]\n", registered_supplies.arr[i].id, human_time.arr);
		print_supply_id_statistics(i);

		free_string(&human_time);
	}
}

void exit_programm() {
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
