#include <stdio.h>

// there's no id 0
typedef struct {
	size_t id;
	size_t adjacent[4];
} Light;

Light grid[2048] = { 0 };
bool picked[2048] = { 0 };
size_t matrix[1681] = { 0 }; // 41^2

void add_unique(size_t id, size_t adjacent[4])
{
	for (int i = 0; i < 4; i++) {
		if (adjacent[i] > 0 && adjacent[i] == id) {
			break;
		}

		if (adjacent[i] == 0) {
			adjacent[i] = id;
			break;
		}
	}
}

void add_connection(size_t id_a, size_t id_b)
{
	grid[id_a].id = id_a;
	add_unique(id_b, grid[id_a].adjacent);
	grid[id_b].id = id_b;
	add_unique(id_a, grid[id_b].adjacent);
}

bool includes(size_t id)
{
	for (int i = 0; i < 4; i++) {
		if (grid[id].adjacent[i] == id) {
			return true;
		}
	}

	return false;
}

bool is_corner(size_t id)
{
	return grid[id].id != 0 && grid[id].adjacent[2] == 0;
}

bool is_edge(size_t id)
{
	return grid[id].id != 0 && grid[id].adjacent[3] == 0;
}

bool is_internal(size_t id)
{
	return grid[id].adjacent[3] != 0;
}

bool is_connected(size_t id_a, size_t id_b)
{
	for (int i = 0; i < 4; i++) {
		if (grid[id_a].adjacent[i] == id_b) {
			return true;
		}
	}
	
	return false;
}

void add_light(size_t id, size_t row, size_t col)
{
	matrix[row * 41 + col] = id;
}

int main()
{
	// Step 1: Parse the input and build an adjacency list
	int n, o, a, b, c, d;
	while ((n = scanf("%d-%d,%d,%d,%d ", &o, &a, &b, &c, &d)) != EOF) {
		if (n >= 2) {
			printf("%d-%d,%d,%d,%d\n", o, a, b, c, d);
			add_connection(o, a);

			if (n >= 3) {
				add_connection(o, b);
			}

			if (n >= 4) {
				add_connection(o, c);
			}

			if (n >= 5) {
				add_connection(o, d);
			}
		}
	}

	// FIXME: Remove before flight
	int i = 1;
	for (;;) {
		size_t id = grid[i].id;
		if (id == 0) break;
		size_t *ptr = grid[i].adjacent;
		printf("ID: %ld -> %ld, %ld, %ld, %ld\n",
				id, *ptr, *(ptr+1), *(ptr+2), *(ptr+3));

		i++;
	}

	// Step 2: Solve the problem
	//
	// Step 2.1: Find a corner, any corner
	
	int corner_id = 1;
	while (grid[corner_id].id != 0) {
		if (is_corner(corner_id)) {
			size_t *ptr = grid[corner_id].adjacent;
			printf("Found corner: %ld -> %ld, %ld, %ld, %ld\n",
					grid[corner_id].id, *ptr, *(ptr+1), *(ptr+2), *(ptr+3));
			break;
		}

		corner_id++;
	};

	picked[corner_id] = true;
	add_light(corner_id, 0, 0);

	// Step 2.2: Find a connecting light on the edge
	int edge_id = 1;
	while (grid[edge_id].id != 0) {
		if (is_connected(corner_id, edge_id) && is_edge(edge_id) && !picked[edge_id]) {
			size_t *ptr = grid[edge_id].adjacent;
			printf("Found a connected edge light: %ld -> %ld, %ld, %ld, %ld\n",
					grid[edge_id].id, *ptr, *(ptr+1), *(ptr+2), *(ptr+3));
			break;
		}

		edge_id++;
	}

	picked[edge_id] = true;
	add_light(edge_id, 0, 1);	// build up the row, until we find a corner

	// Step 2.3: The edge light connects to another edge light or corner light
	
	return 0;
}
