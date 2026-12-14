#ifndef SUPPLY
#define SUPPLY

#include <errno.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <vector.h>
#include <string_vector.h>
#include <time.h>
#include <stdint.h>

typedef struct {
	string name;
	uint32_t id;
	float weight_kg;
	time_t expiry_time;
} product_t; // ~256 bit size
// 8gb = 268mil of this so i think i dont need to always store it on disk

DEFINE_VECTOR_TYPE(product_t)

void print_product_info(product_t prod);

typedef struct {
	vector_product_t products;
	uint32_t id;
	time_t delivery_date;
} supply_t; // ~256 bit size

typedef struct {
	uint32_t start;
	uint32_t end;
} range_t;

DEFINE_VECTOR_TYPE(supply_t)
DEFINE_VECTOR_TYPE(range_t)
DEFINE_VECTOR_TYPE(string)

// global vars + data for uid 
extern vector_range_t supplies_binded_ids;
extern vector_range_t products_binded_ids;
extern vector_string unique_product_names;
extern vector_supply_t registered_supplies;

uint32_t get_range_free_id(vector_range_t* rng);
int bind_range_id(vector_range_t* rng, uint32_t id); // return bool but i to lazy to make it truly bool so its int
int unbind_range_id(vector_range_t* rng, uint32_t id);

void load_supplies_data();
void register_supply(supply_t sup);

float calc_global_weight(const char* name);

void print_global_statistics();
void print_supply_id_statistics(uint32_t id);
void print_all_supplies();

void exit_programm();

#endif
