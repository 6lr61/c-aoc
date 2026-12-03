#include <stdio.h>
#include <stdlib.h>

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

	// squares can now be rotated

	// 1. try to find squares
	// for every starting position
	for (size_t row = 0; row < dim - 1; row++) {
		for (size_t col = 0; col < dim - 1; col++) {
			// even a rorated square, has a top left corner
			if (grid[row][col] != '#') continue;
			
			// try to find a second corner
			for (size_t c = col + 1; c < dim; c++) {
				for (size_t r = row; r < dim; r++) {
					if (grid[r][c] != '#') continue;

					// we've found two potential corners
					long dr = r - row;
					long dc = c - col;

					long nr = row + dc;
					long nc = col - dr;

					if (nc < 0 || nr >= dim) continue;

					if (grid[nr][nc] != '#') continue;

					// we've found three potential corners
					long nnr = nr + dr;
					long nnc = nc + dc;
					if (nnr >= dim || nnc >= dim) continue;

					if (grid[nnr][nnc] == '#') {
						n_squares++;
					}
				}
			}
		}
	}

	printf("n_squares: %ld\n", n_squares);

	return 0;
}
