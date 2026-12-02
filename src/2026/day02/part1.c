#include <stdio.h>

static const char waypoints[] = {'r', 'o', 'y', 'g', 'b', 'v'};
static const size_t length = sizeof(waypoints) / sizeof(*waypoints);

int main()
{
	// read the first character from the program
	//
	// count the number of steps until that character
	// occurs next, from a given starting position
	
	size_t i = 0;
	unsigned long steps = 0;
	char c;

	while ((c = getchar()) != EOF) {
		if (c == '\n') {
			break;
		}

		if (c == waypoints[i]) {
			steps += length;
			continue;
		}

		while (c != waypoints[i]) {
			i = (i + 1) % length;
			steps++;
		}

	}
	
	printf("\nsteps: %ld\n", steps);

	return 0;
}
