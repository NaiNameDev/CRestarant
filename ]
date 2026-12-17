#ifndef DISH
#define DISH

#include <supply.h>

DEFINE_VECTOR_TYPE(float)
DEFINE_VECTOR_TYPE(int64_t) // to return dishes ids we can use in craft with option to return -1 if we cant craft ts

typedef struct {
	string name;
	vector_string needed_products_names;
	vector_float needed_products_kg;
} dish_t;

DEFINE_VECTOR_TYPE(dish_t); // ORDER TYPE

extern vector_dish_t all_dishes;
extern vector_dish_t available_dishes;

void init_dishstorage();

void add_dish_to_menu();

int can_craft(dish_t dish);
void update_stop_list();

int try_to_create_order(vector_dish_t order);
int try_to_create_order_string(vector_string order);

void free_dish_info();

#endif
