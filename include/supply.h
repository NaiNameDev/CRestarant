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

DEFINE_VECTOR_TYPE(string)
DEFINE_HASH_TABLE_TYPE(float) 

typedef struct {
	string name;
	uint32_t id;
	float weight_kg;
	time_t expiry_time;
} product_t; // ~256 bit size
DEFINE_VECTOR_TYPE(product_t)

extern vector_range_t products_binded_ids;
extern hash_table_float product_weight_counter;
extern vector_product_t registered_products;

product_t* get_product_by_id(size_t id);
int kill_product_by_id(uint32_t id);

void print_product_info(product_t prod);
void print_product_info_by_id(size_t id);

product_t* register_product(string name, float weight_kg, time_t expiry);



typedef product_t* product_ptr_t;
DEFINE_VECTOR_TYPE(product_ptr_t)

typedef struct {
	vector_product_ptr_t products;
	uint32_t id;
	time_t delivery_date;
} supply_t; // ~256 bit size
DEFINE_VECTOR_TYPE(supply_t)

extern vector_range_t supplies_binded_ids;
extern vector_supply_t registered_supplies;

supply_t* get_supply_by_id(size_t id);
int kill_supply_by_id(uint32_t id);

void print_supply_statistics(supply_t sup);
void print_supply_statistics_by_id(uint32_t id);
void print_all_supplies();

supply_t* register_supply(time_t delivery_date);



typedef struct {
	product_t** supply_member_link;
	supply_t* supply_link;
} multilink_t; // 128 bit size
DEFINE_VECTOR_TYPE(multilink_t) // sorted list type

extern vector_multilink_t sorted_by_expiration;

void init_datastorage();

float get_global_weight(string name);
void print_global_statistics();

void free_data();
#endif
