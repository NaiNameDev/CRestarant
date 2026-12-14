#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include <vector.h>
#include <string_vector.h>

DEFINE_DYNAMYC_TYPE(int);

int main() {
	string test = from_c_str("hewo!");
	
	concat_str(&test, test);
	concat_str(&test, test);
	concat_str(&test, test);
	concat_str(&test, test);
	fit_size_str(&test);

	push_back_str(&test, 'a');
	push_back_str(&test, 'a');
	push_back_str(&test, 'a');
	push_back_str(&test, 'a');
	fit_size_str(&test);
	
	//clear_str(&test);

	concat_c_str(&test, "testing");
	concat_c_str(&test, "testing");
	concat_c_str(&test, "testing");
	concat_c_str(&test, "testing");
	fit_size_str(&test);

	for (int i = 0; i < test.size + 1; i++) {
		if (test.arr[i] == '\0') {
			printf("N\n");
		}
		printf("%c", test.arr[i]);
	}

	free_str(&test);
}
