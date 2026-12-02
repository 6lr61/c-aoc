#include <stdio.h>
#include <stdlib.h>

#define SIZE 1000

typedef struct {
	size_t id;
	long count;
} List;

// qsort sorts in ascending order
int compar(const void *a, const void *b)
{
	long a_count = ((List*)a)->count;
	long b_count = ((List*)b)->count;

	// one way to fix this: treat 0 as the largest possible number
	// sorting ascending, but 0 is larger than non-zero
	if (a_count == b_count) {
		return 0;
	} else if (a_count < b_count && a_count != 0 || b_count == 0) {
		return -1; // less than
	} else if (a_count > b_count && b_count != 0 || a_count == 0) {
		return 1; // greater than
	} else {
		return 0; // unreachable?
	}
}

int main()
{
	List *list = calloc(SIZE, sizeof(List));

	size_t id;
	while (scanf("%zu", &id) != EOF) {
		list[id].id = id;
		list[id].count++;
	}

	qsort(list, SIZE, sizeof(List), &compar);

	printf("%ld\n", (unsigned long)list[0].id * list[1].id * list[2].id);

	return 0;
}
