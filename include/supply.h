#ifndef SUPPLY
#define SUPPLY

#include <errno.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdint.h>

#include <vector.h>
#include <string_vector.h>
#include <range.h>

typedef struct {
	string name;
	uint32_t id;
	float weight_kg;
	time_t expiry_time;
} product_t; // ~256 bit size
// 8gb = 268mil of this so i think i dont need to always store it on disk

DEFINE_VECTOR_TYPE(product_t)

void print_product_info(product_t prod);
void print_product_id_info(product_t prod);

typedef struct {
	vector_product_t products;
	uint32_t id;
	time_t delivery_date;
} supply_t; // ~256 bit size

DEFINE_VECTOR_TYPE(supply_t)
DEFINE_VECTOR_TYPE(string)

// global vars + data for uid 
extern vector_range_t supplies_binded_ids;
extern vector_range_t products_binded_ids;
extern vector_string unique_product_names;
extern vector_supply_t registered_supplies;

void register_supply(supply_t sup);

float calc_global_weight(const char* name);

void print_global_statistics();
void print_supply_id_statistics(uint32_t id);
void print_all_supplies();

void free_data();

#endif
