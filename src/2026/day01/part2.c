#include <stdio.h>
#include <stdlib.h>

#define SIZE 1000

typedef struct {
	size_t id;
	long count;
} List;

int compar(const void *a, const void *b)
{
	long a_count = ((List*)a)->count;
	long b_count = ((List*)b)->count;

	if (a_count < b_count) {
		return -1;
	} else if (a_count > b_count) {
		return 1;
	} else {
		return 0;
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

	while (list->count == 0) {
		list++;
	}

	printf("%ld\n", (unsigned long)list[0].id * list[1].id * list[2].id);

	return 0;
}
