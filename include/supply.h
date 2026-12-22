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

#define UNIX_DAY 86400
#define UNIX_HOUR 3600

DEFINE_VECTOR_TYPE(string)

typedef struct product_t product_t;

typedef product_t* product_ptr_t;
DEFINE_VECTOR_TYPE(product_ptr_t)

typedef vector_product_ptr_t* holder_t;
DEFINE_VECTOR_TYPE(holder_t)
DEFINE_HASH_TABLE_TYPE(holder_t)

struct product_t {
	string name;
	uint32_t id;
	float weight_kg;
	time_t expiry_time;

	vector_holder_t holders;
}; // ~256-512 bit size

extern vector_range_t products_binded_ids;
extern vector_product_ptr_t registered_products;

extern hash_table_holder_t sorted_products; // sorted by exproductfc

product_t* get_product_by_id(size_t id);
void kill_product(product_t* to_kill);
void kill_product_by_id(uint32_t id);
void clear_expired();

void print_product_info(product_t prod);
void print_product_info_by_id(size_t id);

product_t* register_product(string name, float weight_kg, time_t expiry);



typedef struct supply_t supply_t;

typedef supply_t* supply_ptr_t;
DEFINE_VECTOR_TYPE(supply_ptr_t)

struct supply_t {
	vector_product_ptr_t products;
	uint32_t id;
	time_t delivery_date;
}; // ~256 bit size

extern vector_range_t supplies_binded_ids;
extern vector_supply_ptr_t registered_supplies;

supply_t* get_supply_by_id(size_t id);
void kill_supply(supply_t* to_kill);
void kill_supply_by_id(uint32_t id);

void print_supply_statistics(supply_t sup);
void print_supply_statistics_by_id(uint32_t id);
void print_all_supplies();

supply_t* register_supply(time_t delivery_date);
void link_product_to_supply(product_t* prod, supply_t* sup);



void init_datastorage();

float get_global_weight(string name);
void print_recomendations();
void print_global_statistics();

void free_data();
#endif
