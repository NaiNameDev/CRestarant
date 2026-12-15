#include <range.h>

uint32_t get_range_free_id(vector_range_t* rng) {
	if (rng->size == 0) return 0;
	if (rng->arr[0].start != 0) return 0;
	return rng->arr[0].end + 1;
}
int bind_range_id(vector_range_t* rng, uint32_t id) {
	if (rng->size == 0) {
		push_back_vector_range_t(rng, (range_t){id, id});
		return 1;
	}
	
	// if outside everything
	if (id - rng->arr[rng->size - 1].end == 1) {
		rng->arr[rng->size - 1].end++;
		return 1;
	}
	else if (rng->arr[0].start - id == 1){
		rng->arr[0].start--;
		return 1;
	}
	else if (id > rng->arr[rng->size - 1].end){
		push_back_vector_range_t(rng, (range_t){id, id});
		return 1;
	}
	else if (id < rng->arr[0].start){
		push_forward_vector_range_t(rng, (range_t){id, id});
		return 1;
	}
	else if (rng->size == 1) return 0; // if inside single range

	// if inside range_t hall
	for (size_t i = 0; i < rng->size - 1; i++) {
		if (rng->arr[i].end < id && id < rng->arr[i + 1].start) {
			// if joined to something
			if (id - rng->arr[i].end == 1 && rng->arr[i + 1].start - id == 1) {
				rng->arr[i + 1].start = rng->arr[i].start;
				erase_at_vector_range_t(rng, i);
				return 1; // succes
			}
			else if (id - rng->arr[i].end == 1) {
				rng->arr[i].end++;
				return 1;
			}
			else if (rng->arr[i + 1].start - id == 1) {
				rng->arr[i + 1].start--;
				return 1;
			}
			// if not joined to something
			insert_at_vector_range_t(rng, i+1, (range_t){id, id});
			return 1;
		}
	}

	return 0; // inside something
}
int unbind_range_id(vector_range_t* rng, uint32_t id) {
	if (rng->size == 0) {
		printf("ERR: no data about binded ids, list is empty!!");
		return 0;
	}
	
	for (size_t i = 0; i < rng->size; i++) {
		if (rng->arr[i].end >= id && id >= rng->arr[i].start) {
			// if we find island
			if (rng->arr[i].end == id && id == rng->arr[i].start) {
				erase_at_vector_range_t(rng, i);
				return 1; // succes
			}
			// bites form sides
			else if (rng->arr[i].end == id) {
				rng->arr[i].end--;
				return 1;
			}
			else if (rng->arr[i].start == id) {
				rng->arr[i].start++;
				return 1;
			}
			// if you deep inside someone MAKE HALL IN HIM!! ahaha
			insert_at_vector_range_t(rng, i + 1, (range_t){id + 1, rng->arr[i].end});
			rng->arr[i].end = id - 1;
			return 1;
		}
	}

	return 0; // index already empty
}
