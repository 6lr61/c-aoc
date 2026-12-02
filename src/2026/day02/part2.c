#include <stdio.h>
#include <stdlib.h>

static const char waypoints[] = {'r', 'o', 'y', 'g', 'b', 'v'};
static const size_t length = sizeof(waypoints) / sizeof(*waypoints);

// 0. the robot starts at r, always
// 1. the most preferable way is a sequence of alike
// 2. the second most preferable way is the waypoints
// 	in reverse order
// 3. keep track of new location

bool all_taken(bool *taken, int *count)
{
	for (size_t i = 0; i < length; i++) {
		if (!taken[i] && count[i] != 0) {
			return false;
		}
	}

	return true;
}

int main()
{
	int *count = calloc(length, sizeof(*waypoints));
	bool *taken = calloc(length, sizeof(bool));

	// 1. find and group all alike
	char c;
	while ((c = getchar()) != EOF) {
		if (c == '\n') break;

		switch (c) {
			case 'r':
				count[0]++;
				break;
			case 'o':
				count[1]++;
				break;
			case 'y':
				count[2]++;
				break;
			case 'g':
				count[3]++;
				break;
			case 'b':
				count[4]++;
				break;
			case 'v':
				count[5]++;
				break;
		}
	}

	// 2. finding the next best subpath
	// starting at 'r' -> i = 0
	count[0]++;
	
	size_t i = 0;
	unsigned long distance = 0;

	while (!all_taken(taken, count)) {
		for (size_t offset = 0; offset < length; offset++) {
			size_t index = (length + i - offset) % length;
			if (!taken[index] && count[index] != 0) {
				taken[index] = true;
				int d = length * (count[index] - 1);
				distance += (length + index - i) % length + d;

				i = index;
				break;
			}
		}
	}

	printf("%ld\n", distance);

	return 0;
}
