#ifndef STRING
#define STRING

#include <time.h>
#include <stdint.h>

typedef struct {
	size_t capacity;
	size_t size;
	char* arr;
} string;

FORCE_INLINE string malloc_string(size_t cap);
FORCE_INLINE string from_c_string(char* str);
FORCE_INLINE string clone_string(string o);
FORCE_INLINE void free_string(string* v);

FORCE_INLINE void clear_string(string* v);
FORCE_INLINE void fit_size_string(string* v);

FORCE_INLINE void push_back_string(string* v, char var);
FORCE_INLINE void concat_string(string* v, string* var);
FORCE_INLINE void concat_c_string(string* v, char* var);

FORCE_INLINE string unix_time_to_string(time_t t);

// fnv1a hash function
FORCE_INLINE uint32_t hash_string(string str);

#include "string_vector.inl"

#endif
