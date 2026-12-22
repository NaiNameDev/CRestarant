#include <dish.h>

vector_dish_t all_dishes;
vector_dish_t available_dishes;

void init_dishstorage() {
	all_dishes = malloc_vector_dish_t(0);
	available_dishes = malloc_vector_dish_t(0);
}

void add_dish_to_menu(dish_t dish) {
	push_back_vector_dish_t(&all_dishes, dish);
}

int can_craft_dish(dish_t dish) {
	size_t counter = 0;

	for (size_t j = 0; j < dish.needed_products_names.size; j++) {
		float kg_grabed = 0.0f;
		
		vector_product_ptr_t* arr = get_hash_table_holder_t(sorted_products, dish.needed_products_names.arr[j]);
		if (arr == NULL) return 0;
		for (size_t k = 0; k < arr->size; k++) {
			printf("%f\n", kg_grabed);
			if (kg_grabed + arr->arr[k]->weight_kg >= dish.needed_products_kg.arr[j]) {
				counter++;
				break;
			}
			
			kg_grabed += arr->arr[k]->weight_kg;
		}
	}

	printf("%u =? %u\n", counter, dish.needed_products_names.size);
	return counter == dish.needed_products_names.size;
}

void update_stop_list() {
	free_vector_dish_t(&available_dishes);

	for (size_t i = 0; i < all_dishes.size; i++) {
		if (can_craft_dish(all_dishes.arr[i])) {
			push_back_vector_dish_t(&available_dishes, all_dishes.arr[i]);
		}
	}
}

int try_to_create_order(vector_dish_t order) {
	for (size_t i = 0; i < order.size; i++) {
		if (!can_craft_dish(order.arr[i])) {
			return 0;
		}
	}

	for (size_t i = 0; i < order.size; i++) {
		for (size_t j = 0; j < order.arr[i].needed_products_names.size; j++) {
			float kg_grabed = 0.0f;
			
			vector_product_ptr_t* arr = get_hash_table_holder_t(sorted_products, order.arr[i].needed_products_names.arr[j]);
			for (size_t k = 0; k < arr->size; k++) {
				if (kg_grabed + arr->arr[k]->weight_kg >= order.arr[i].needed_products_kg.arr[j]) {
					kg_grabed = order.arr[i].needed_products_kg.arr[j];
					arr->arr[k]->weight_kg -= order.arr[i].needed_products_kg.arr[j];
					break;
				}
				
				kg_grabed += arr->arr[k]->weight_kg;
				kill_product(arr->arr[k]);
			}
		}
	}

	return 1;
}
int try_to_create_order_string(vector_string order) {
	vector_dish_t dish_order = malloc_vector_dish_t(0);

	for (size_t i = 0; i < order.size; i++) {
		size_t j = 0;
		for (j = 0; j < all_dishes.size; j++) {
			if (strcmp(all_dishes.arr[j].name.arr, order.arr[i].arr) == 0) {
				push_back_vector_dish_t(&dish_order, all_dishes.arr[j]);
				break;
			}
		}
		if (j == all_dishes.size) {
			free_vector_dish_t(&dish_order);
			return 0;
		}
	}

	int ret = try_to_create_order(dish_order);
	free_vector_dish_t(&dish_order);
	return ret;
}

void free_dish_info() {
	for (size_t i = 0; i < all_dishes.size; i++) {
		free_string(&all_dishes.arr[i].name);
		free_vector_float(&all_dishes.arr[i].needed_products_kg);

		for (size_t j = 0; j < all_dishes.arr[i].needed_products_names.size; j++) {
			free_string(&all_dishes.arr[i].needed_products_names.arr[j]);
		}
		
		free_vector_string(&all_dishes.arr[i].needed_products_names);
	}

	// this is link list
	free_vector_dish_t(&available_dishes);
}
