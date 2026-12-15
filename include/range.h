#ifndef RANGE
#define RANGE

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <vector.h>

typedef struct {
	uint32_t start;
	uint32_t end;
} range_t;

DEFINE_VECTOR_TYPE(range_t)

uint32_t get_range_free_id(vector_range_t* rng);
int bind_range_id(vector_range_t* rng, uint32_t id); // return bool but i to lazy to make it truly bool so its int
int unbind_range_id(vector_range_t* rng, uint32_t id);

#endif
