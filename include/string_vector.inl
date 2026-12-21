FORCE_INLINE string malloc_string(size_t cap) { 
	cap++;
	char* ret = (char*)malloc(cap);
	if (ret == NULL) {
		fprintf(stderr, "CIRT ERR: cant allocate string memory(maybe not enough ram), some data may be lost!!\n");
		exit(EXIT_FAILURE);
	}
	ret[0] = '\0';
	
	return (string){cap, 0, ret};
}
FORCE_INLINE string from_c_string(char* str) { 
	size_t size = strlen(str);
	char* ret = (char*)malloc(size + 1);
	if (ret == NULL) {
		fprintf(stderr, "CIRT ERR: cant allocate string memory(maybe not enough ram), some data may be lost!!\n");
		exit(EXIT_FAILURE);
	}
	
	ret[size] = '\0';
	memcpy(ret, str, size);
	
	return (string){size + 1, size, ret};
}
FORCE_INLINE string clone_string(string o) {
	char* ret = (char*)malloc(o.size + 1);
	if (ret == NULL) {
		fprintf(stderr, "CIRT ERR: cant allocate string memory(maybe not enough ram), some data may be lost!!\n");
		exit(EXIT_FAILURE);
	}
	
	memcpy(ret, o.arr, o.size + 1);

	return (string){o.size + 1, o.size, ret};
}
FORCE_INLINE void free_string(string* v) {
	if (v->arr == NULL) {
		printf("WARN: trying to double free vector");
		return;
	}
	free(v->arr);
	v->arr = NULL;
	v->size = 0;
	v->capacity = 0;
}



FORCE_INLINE void clear_string(string* v) {
	v->size = 0;
	v->arr[0] = '\0';
}
FORCE_INLINE void fit_size_string(string* v) {
	v->arr = realloc(v->arr, v->size + 1);
	if (v->arr == NULL) {
		fprintf(stderr, "CIRT ERR: cant reallocate string memory(maybe not enough ram), some data may be lost!!\n");
		exit(EXIT_FAILURE);
	}
	v->capacity = v->size + 1;
}



FORCE_INLINE void push_back_string(string* v, char var) {
	if (v->size + 2 > v->capacity) {
		v->arr = realloc(v->arr, sizeof(char) * ((v->size + 2) * 2));
		if (v->arr == NULL) {
			fprintf(stderr, "CIRT ERR: cant reallocate string memory(maybe not enough ram), some data may be lost!!\n");
			exit(EXIT_FAILURE);
		}
		v->capacity = (v->size + 2) * 2;
	}
	
	v->arr[v->size] = var;
	v->arr[v->size + 1] = '\0';
	v->size++;
}
FORCE_INLINE void concat_string(string* v, string* var) {
	if (v->size + var->size + 2 > v->capacity) {
		v->arr = realloc(v->arr, sizeof(char) * ((v->size + var->size + 2) * 2));
		if (v->arr == NULL) {
			fprintf(stderr, "CIRT ERR: cant reallocate string memory(maybe not enough ram), some data may be lost!!\n");
			exit(EXIT_FAILURE);
		}
		v->capacity = (v->size + var->size + 2) * 2;
	}
	
	memcpy((v->arr + v->size), var->arr, var->size);
	
	v->arr[v->size + var->size] = '\0';
	v->size += var->size;
}
FORCE_INLINE void concat_c_string(string* v, char* var) {
	size_t size = strlen(var);
	
	if (v->size + size > v->capacity) {
		v->arr = realloc(v->arr, sizeof(char) * ((v->size + size + 2) * 2));
		if (v->arr == NULL) {
			fprintf(stderr, "CIRT ERR: cant reallocate string memory(maybe not enough ram), some data may be lost!!\n");
			exit(EXIT_FAILURE);
		}
		v->capacity = (v->size + size + 2) * 2;
	}

	memcpy((v->arr + v->size), var, sizeof(char) * size);
	
	v->arr[v->size + size] = '\0';
	v->size += size;
}

FORCE_INLINE string unix_time_to_string(time_t t) {
	long days = t / 86400;
	long hours = (t % 86400) / 3600;
	long minutes = (t % 3600) / 60;
	long seconds = t % 60;

	int len = snprintf(NULL, 0, "%lld days, %lld hours, %lld minutes, %lld seconds", days, hours, minutes, seconds);
	char* buff = malloc(len+1);
	snprintf(buff, len+1, "%lld days, %lld hours, %lld minutes, %lld seconds", days, hours, minutes, seconds);
	
	string ret = from_c_string(buff);
	
	free(buff);

	return ret;
}

FORCE_INLINE uint32_t hash_string(string str) {
    uint32_t h = 2166136261u;
	char* s = str.arr;
    while (*s) {
        h ^= (unsigned char)*s;
        h *= 16777619u;
        s++;
    }
    return h;
}
