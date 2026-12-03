#include <stdio.h>
#include <stdlib.h>

// If you're doing AoC at home,
// don't use inverted logic!

int main()
{
	// 0. read the grid into an array in memory
	// the grid is a square
	char *line = NULL;
	size_t bufsize = 0;
	
	ssize_t n = getline(&line, &bufsize, stdin);
	size_t dim = n - 1;
	char **rows = malloc(dim * sizeof(char**));
	size_t i = 0;
	rows[i++] = line;
	line = NULL;

	while (getline(&line, &bufsize, stdin) != -1) {
		rows[i++] = line;
		line = NULL;
	}

	char **grid = rows;
	unsigned long n_squares = 0;

	// 1. try to find squares
	// for every starting position
	for (size_t row = 0; row < dim - 1; row++) {
		for (size_t col = 0; col < dim - 1; col++) {
			// try to find at least one square
			if (grid[row][col] != '#') continue;
			
			// try to find the other three corners
			// top-right corner
			for (size_t c = col + 1; c < dim; c++) {
				if (grid[row][c] != '#') continue;

				// bottom-left corner
				for (size_t r = row + 1; r < dim; r++) {
					if (grid[r][col] != '#' || r - row != c - col) continue;

					// bottom-right corner / diagonal corner
					if (grid[r][c] == '#') n_squares++;
				}
			}
		}
	}

	printf("n_squares: %ld\n", n_squares);

	return 0;
}
