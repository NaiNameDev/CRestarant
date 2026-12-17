#ifndef SUPPLY
#define SUPPLY

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdint.h>

#include <vector.h>
#include <string_vector.h>
#include <hash_table.h>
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
void print_product_info_by_id(size_t id);

typedef struct {
	vector_product_t products;
	uint32_t id;
	time_t delivery_date;
} supply_t; // ~256 bit size

DEFINE_VECTOR_TYPE(supply_t)
DEFINE_VECTOR_TYPE(string)
DEFINE_HASH_TABLE_TYPE(float) 

// global vars + data for uid 
extern vector_range_t supplies_binded_ids;
extern vector_range_t products_binded_ids;
extern hash_table_float product_weight_counter;
extern vector_supply_t registered_supplies;

void init_datastorage();

product_t* get_product_by_id(size_t id);
supply_t* get_supply_by_id(size_t id);

void register_supply(supply_t sup);

float get_global_weight(string name);

void print_global_statistics();
void print_supply_id_statistics(uint32_t id);
void print_all_supplies();

void free_data();

#endif
