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

	for (size_t i = 0; i < dish.needed_products_names.size; i++) {
		if (get_global_weight(dish.needed_products_names.arr[i]) >= dish.needed_products_kg.arr[i]) counter++;
	}

	return counter == dish.needed_products_kg.size;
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
		// make order logic here
	}

	return 1;
}
int try_to_create_order_string(vector_string order) {
	vector_dish_t dish_order;
	for (size_t i = 0; i < order.size; i++) {
		for (size_t j = 0; j < all_dishes.size; j++) {
			if (strcmp(all_dishes.arr[j].name.arr, order.arr[i].arr)) {
				push_back_vector_dish_t(&dish_order, all_dishes.arr[j]);
				continue;
			}
		}
	}

	int ret = try_to_create_order(dish_order);
	free_vector_dish_t(&dish_order);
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
