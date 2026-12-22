#ifndef HASH_TABLE
#define HASH_TABLE

#define DEFINE_HASH_TABLE_TYPE(TYPE) \
typedef struct _node_##TYPE {\
	string name;\
	uint32_t hash;\
	TYPE value;\
	struct _node_##TYPE* left;\
	struct _node_##TYPE* right;\
} _node_##TYPE;\
\
typedef struct {\
	_node_##TYPE* first_node;\
	TYPE basic_return;\
} hash_table_##TYPE;\
\
static hash_table_##TYPE init_table_##TYPE(TYPE basic_return) {\
	return (hash_table_##TYPE){NULL, basic_return};\
}\
static _node_##TYPE** find_hash_table_##TYPE(hash_table_##TYPE* table, uint32_t* hash, string name) {\
	if (table->first_node == NULL) return NULL;\
\
	_node_##TYPE** cur = &table->first_node;\
	while(1) {\
		if ((*cur)->hash == *hash) {\
			if (strcmp((*cur)->name.arr, name.arr) == 0) {\
				break;\
			}\
			*hash ^= 16777619u;\
			cur = &table->first_node;\
		}\
		if ((*cur)->hash > *hash) {\
			if ((*cur)->right == NULL) {\
				cur = &((*cur)->right);\
				break;\
			}\
			cur = &((*cur)->right);\
		}\
		if ((*cur)->hash < *hash) {\
			if ((*cur)->left == NULL) {\
				cur = &((*cur)->left);\
				break;\
			}\
			cur = &((*cur)->left);\
		}\
	}\
	return cur;\
}\
static TYPE* get_hash_table_ptr_##TYPE(hash_table_##TYPE table, string name) {\
	uint32_t hash = hash_string(name);\
	_node_##TYPE** ret = find_hash_table_##TYPE(&table, &hash, name);\
\
	if (ret == NULL) {\
		return NULL;\
	}\
	if ((*ret) == NULL) {\
		return NULL;\
	}\
\
	return &(*ret)->value;\
}\
static TYPE get_hash_table_##TYPE(hash_table_##TYPE table, string name) {\
	uint32_t hash = hash_string(name);\
	_node_##TYPE** cur = find_hash_table_##TYPE(&table, &hash, name);\
\
	if (cur == NULL) {\
		return table.basic_return;\
	}\
	if ((*cur) == NULL) {\
		return table.basic_return;\
	}\
\
	return (*cur)->value;\
}\
static void insert_hash_table_##TYPE(hash_table_##TYPE* table, string name, TYPE val);\
\
static void genocide_to_tree_##TYPE(hash_table_##TYPE* table, _node_##TYPE* start) {\
	size_t size = 1, capacity = 10;\
	_node_##TYPE** poor_queue = malloc(sizeof(_node_##TYPE**) * capacity);\
\
	*poor_queue = start;\
\
	while(size != 0) {\
		if ((*poor_queue)->left != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE**) * capacity);\
			}\
			poor_queue[size++] = (*poor_queue)->left;\
		}\
		if ((*poor_queue)->right != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE**) * capacity);\
			}\
			poor_queue[size++] = (*poor_queue)->right;\
		}\
\
		insert_hash_table_##TYPE(table, (*poor_queue)->name, (*poor_queue)->value);\
\
		free_string(&(*poor_queue)->name);\
		free(*poor_queue);\
\
		memmove(poor_queue, poor_queue + 1, sizeof(_node_##TYPE**) * --size);\
	}\
	free(poor_queue);\
	\
}\
static void insert_hash_table_##TYPE(hash_table_##TYPE* table, string name, TYPE val) {\
	uint32_t hash = hash_string(name);\
	if (table->first_node == NULL) {\
		table->first_node = malloc(sizeof(_node_##TYPE));\
		if (table->first_node == NULL) {\
			fprintf(stderr, "CIRT ERR: cant allocate hash_table memory(maybe not enough ram), some data may be lost!!\n");\
			exit(EXIT_FAILURE);\
		}\
\
		*table->first_node = (_node_##TYPE){clone_string(name), hash, val, NULL, NULL};\
		return;\
	}\
\
	_node_##TYPE** cur = find_hash_table_##TYPE(table, &hash, name);\
	if ((*cur) == NULL) {\
		*cur = malloc(sizeof(_node_##TYPE));\
		if (*cur == NULL) {\
			fprintf(stderr, "CIRT ERR: cant allocate hash_table memory(maybe not enough ram), some data may be lost!!\n");\
			exit(EXIT_FAILURE);\
		}\
\
		**cur = (_node_##TYPE){clone_string(name), hash, val, NULL, NULL};\
		return;\
	}\
	if (val == table->basic_return) {\
		_node_##TYPE clone = **cur;\
		free_string(&(*cur)->name);\
		free(*cur);\
		*cur = NULL;\
\
		if (clone.left != NULL) {\
			genocide_to_tree_##TYPE(table, clone.left);\
		}\
		if (clone.right != NULL) {\
			genocide_to_tree_##TYPE(table, clone.right);\
		}\
\
		return;\
	}\
	(*cur)->value = val;\
}\
static vector_string get_all_names_##TYPE(hash_table_##TYPE table) {\
	vector_string ret = malloc_vector_string(0);\
	size_t size = 1, capacity = 10;\
	_node_##TYPE* poor_queue = malloc(sizeof(_node_##TYPE) * capacity);\
\
	*poor_queue = *table.first_node;\
\
	while(size != 0) {\
		if (poor_queue->left != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE) * capacity);\
			}\
			poor_queue[size++] = *poor_queue->left;\
		}\
		if (poor_queue->right != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE) * capacity);\
			}\
			poor_queue[size++] = *poor_queue->right;\
		}\
\
		push_back_vector_string(&ret, (*poor_queue).name);\
\
		memmove(poor_queue, poor_queue + 1, sizeof(_node_##TYPE) * --size);\
	}\
	free(poor_queue);\
	\
	return ret;\
}\
static void print_node_tree_##TYPE(hash_table_##TYPE table) {\
	if (table.first_node == NULL) return;\
	size_t size = 1, capacity = 10;\
	_node_##TYPE* poor_queue = malloc(sizeof(_node_##TYPE) * capacity);\
\
	*poor_queue = *table.first_node;\
\
	while(size != 0) {\
		if (poor_queue->left != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE) * capacity);\
			}\
			poor_queue[size++] = *poor_queue->left;\
		}\
		if (poor_queue->right != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE) * capacity);\
			}\
			poor_queue[size++] = *poor_queue->right;\
		}\
\
		printf("%s\n", (*poor_queue).name.arr);\
\
		memmove(poor_queue, poor_queue + 1, sizeof(_node_##TYPE) * --size);\
	}\
\
	free(poor_queue);\
}\
static void free_hash_table_##TYPE(hash_table_##TYPE* table) {\
	if (table->first_node == NULL) return;\
\
	size_t size = 1, capacity = 10;\
	_node_##TYPE** poor_queue = malloc(sizeof(_node_##TYPE**) * capacity);\
\
	*poor_queue = table->first_node;\
\
	while(size != 0) {\
		if ((*poor_queue)->left != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE**) * capacity);\
			}\
			poor_queue[size++] = (*poor_queue)->left;\
		}\
		if ((*poor_queue)->right != NULL) {\
			if (size + 1 > capacity) {\
				capacity *= 2;\
				poor_queue = realloc(poor_queue, sizeof(_node_##TYPE**) * capacity);\
			}\
			poor_queue[size++] = (*poor_queue)->right;\
		}\
\
		free_string(&(*poor_queue)->name);\
		free(*poor_queue);\
\
		memmove(poor_queue, poor_queue + 1, sizeof(_node_##TYPE**) * --size);\
	}\
	free(poor_queue);\
}\

#endif
