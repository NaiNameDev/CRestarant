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

extern vector_dish_t available_dishes;
extern vector_string stop_list;

void update_stop_list();

vector_int64_t get_dish_craft_ids(dish_t dish);
int craft_dish(string name);

#endif
