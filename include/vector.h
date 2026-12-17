#ifndef VECTOR
#define VECTOR

#define FORCE_INLINE inline __attribute__((always_inline))

#define DEFINE_VECTOR_TYPE(TYPE) \
typedef struct {\
	size_t capacity;\
	size_t size;\
	TYPE* arr;\
} vector_##TYPE;\
\
inline __attribute__((always_inline))\
vector_##TYPE malloc_vector_##TYPE(size_t cap) { \
	TYPE* ret = (TYPE*)malloc(sizeof(TYPE) * cap);\
	if (ret == NULL) {\
		fprintf(stderr, "CIRT ERR: cant allocate vector memory(maybe not enough ram), some data may be lost!!\n");\
		exit(EXIT_FAILURE);\
	}\
\
	return (vector_##TYPE){cap, 0, ret};\
}\
inline __attribute__((always_inline))\
vector_##TYPE clone_vector_##TYPE(vector_##TYPE o) {\
	vector_##TYPE ret = malloc_vector_##TYPE(o.size);\
	memcpy(ret.arr, o.arr, sizeof(TYPE) * o.size);\
	ret.size = o.size;\
\
	return ret;\
}\
inline __attribute__((always_inline))\
void free_vector_##TYPE(vector_##TYPE* v) {\
	if (v->arr == NULL) {\
		printf("WARN: trying to double free vector\n");\
		return;\
	}\
	free(v->arr);\
	v->arr = NULL;\
}\
\
\
\
inline __attribute__((always_inline))\
void clear_vector_##TYPE(vector_##TYPE* v) {\
	v->size = 0;\
}\
inline __attribute__((always_inline))\
void fit_size_vector_##TYPE(vector_##TYPE* v) {\
	v->arr = realloc(v->arr, sizeof(TYPE) * v->size);\
	if (v->arr == NULL) {\
		fprintf(stderr, "CIRT ERR: cant reallocate vector memory(maybe not enough ram), some data may be lost!!\n");\
		exit(EXIT_FAILURE);\
	}\
	v->capacity = v->size;\
}\
inline __attribute__((always_inline))\
void fill_zeros_vector_##TYPE(vector_##TYPE* v) {\
	v->size = v->capacity;\
	memset(v->arr, 0, sizeof(TYPE) * v->capacity);\
}\
\
\
\
inline __attribute__((always_inline))\
void insert_at_vector_##TYPE(vector_##TYPE* v, size_t pos, TYPE var) {\
	if (v->size + 1 > v->capacity) {\
		v->arr = realloc(v->arr, sizeof(TYPE) * ((v->size + 2) * 2));\
		if (v->arr == NULL) {\
			fprintf(stderr, "CIRT ERR: cant reallocate vector memory, some data may be lost!!\n");\
			exit(EXIT_FAILURE);\
		}\
		v->capacity = (v->size + 2) * 2;\
	}\
	memmove(v->arr + pos + 1, v->arr + pos, sizeof(TYPE) * (v->size - pos));\
	v->arr[pos] = var;\
	v->size++;\
}\
inline __attribute__((always_inline))\
void erase_at_vector_##TYPE(vector_##TYPE* v, size_t pos) {\
	memmove(v->arr + pos, v->arr + pos + 1, sizeof(TYPE) * (v->size - pos - 1));\
	v->size--;\
}\
\
\
\
inline __attribute__((always_inline))\
void push_forward_vector_##TYPE(vector_##TYPE* v, TYPE var) {\
	if (v->size + 1 > v->capacity) {\
		v->arr = realloc(v->arr, sizeof(TYPE) * ((v->size + 2) * 2));\
		if (v->arr == NULL) {\
			fprintf(stderr, "CIRT ERR: cant reallocate vector memory, some data may be lost!!\n");\
			exit(EXIT_FAILURE);\
		}\
		v->capacity = (v->size + 2) * 2;\
	}\
	memmove(v->arr + 1, v->arr, sizeof(TYPE) * v->size);\
	v->arr[0] = var;\
	v->size++;\
}\
inline __attribute__((always_inline))\
void push_back_vector_##TYPE(vector_##TYPE* v, TYPE var) {\
	if (v->size + 1 > v->capacity) {\
		v->arr = realloc(v->arr, sizeof(TYPE) * ((v->size + 2) * 2));\
		if (v->arr == NULL) {\
			fprintf(stderr, "CIRT ERR: cant reallocate vector memory, some data may be lost!!\n");\
			exit(EXIT_FAILURE);\
		}\
		v->capacity = (v->size + 2) * 2;\
	}\
	v->arr[v->size] = var;\
	v->size++;\
}\
inline __attribute__((always_inline))\
void concat_vector_##TYPE(vector_##TYPE* v, vector_##TYPE* var) {\
	if (v->size + var->size > v->capacity) {\
		v->arr = realloc(v->arr, sizeof(TYPE) * ((v->size + var->size + 2) * 2));\
		if (v->arr == NULL) {\
			fprintf(stderr, "CIRT ERR: cant reallocate vector memory(maybe not enough ram), some data may be lost!!\n");\
			exit(EXIT_FAILURE);\
		}\
		v->capacity = (v->size + var->size + 2) * 2;\
	}\
	memcpy((v->arr + v->size), var->arr, sizeof(TYPE) * var->size);\
	v->size += var->size;\
}

#endif
