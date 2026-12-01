#include <stdio.h>

static int list[1000];

int main()
{
	size_t id;
	while (scanf("%zu", &id) != EOF) {
		list[id]++;	
	}

	int first = 0, second = 0, third = 0;
	size_t first_id = 0, second_id = 0, third_id = 0;

	// we want to find the three least common now
	for (size_t id = 0; id < 1000; id++) {
		if (list[id] == 0) continue;

		int count = list[id];

		if (count < first || first == 0) {
			third = second;
			third_id = second_id;
			second = first;
			second_id = first_id;
			first = count;
			first_id = id;
		} else if (count < second || second == 0) {
			third = second;
			third_id = second_id;
			second = count;
			second_id = id;
		} else if (count < third || third == 0) {
			third = count;
			third_id = id;
		}
	}

	printf("%ld\n", (unsigned long)first_id * second_id * third_id);

	return 0;
}
