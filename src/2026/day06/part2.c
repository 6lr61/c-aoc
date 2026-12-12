#include <stdio.h>

#define ARRAY_SIZE 2048
#define QUEUE_SIZE 2048
#define ROW_LENGTH 46

typedef size_t light_id;

// there's no id 0
typedef struct {
	light_id id;
	light_id adjacent[4];
} Light;

typedef struct {
	size_t i_head;
	size_t i_tail;
	light_id queue[QUEUE_SIZE];
} Queue;

typedef struct {
	int row;
	int col;
} Edge;

Light list[ARRAY_SIZE] = { 0 };		// adjacency list
bool visited[ARRAY_SIZE] = { 0 };	// BFS searched bitmap
bool ring[ARRAY_SIZE] = { 0 };	// make a note of the "rings"
light_id grid[ARRAY_SIZE] = { 0 };

// Adjacency list helper functions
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
	list[id_a].id = id_a;
	add_unique(id_b, list[id_a].adjacent);
	list[id_b].id = id_b;
	add_unique(id_a, list[id_b].adjacent);
}

// Graph traversal helper functions
bool is_corner(size_t id)
{
	return list[id].id != 0 && list[id].adjacent[2] == 0;
}

bool is_edge(size_t id)
{
	return list[id].id != 0 && list[id].adjacent[3] == 0;
}

bool is_internal(size_t id)
{
	return list[id].adjacent[3] != 0;
}

bool is_connected(size_t id_a, size_t id_b)
{
	for (int i = 0; i < 4; i++) {
		if (list[id_a].adjacent[i] == id_b) {
			return true;
		}
	}
	
	return false;
}

// Queue helper functions
void enqueue(Queue *queue, light_id id)
{
	queue->i_tail = (queue->i_tail + 1) % QUEUE_SIZE;
	queue->queue[queue->i_tail] = id;
}

light_id dequeue(Queue *queue)
{
	queue->i_head = (queue->i_head + 1) % QUEUE_SIZE;
	return queue->queue[queue->i_head];
}

bool is_queue_not_empty(Queue *queue)
{
	return queue->i_head != queue->i_tail;
}

// Grid drawing helper functions
void draw(size_t row, size_t col, light_id id)
{
	printf("drawing %zu at (%zu, %zu)\n", id, row, col);
	grid[row*ROW_LENGTH + col] = id;
}

// Rotation helper
// East, South, West, North
void rotate_90(int *dr, int *dc) {
	// East -> South
	if (*dr == 0 && *dc == 1) {
		*dr = 1;
		*dc = 0;
	// South -> West
	} else if (*dr == 1 && *dc == 0) {
		*dr = 0;
		*dc = -1;
	// West -> North
	} else if (*dr == 0 && *dc == -1) {
		*dr = -1;
		*dc = 0;
	// North -> East
	} else {
		*dr = 0;
		*dc = 1;
	}
}

int main()
{
	// Step 1: Parse the input and build an adjacency list
	int n, o, a, b, c, d;
	while ((n = scanf("%d-%d,%d,%d,%d ", &o, &a, &b, &c, &d)) != EOF) {
		if (n >= 2) {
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

	// Step 2: Solve the problem
	//
	// Step 2.1: Pick a corner on the outer most ring
	
	size_t row = 0;
	size_t col = 0;
	
	int corner_id = 1;
	while (list[corner_id].id != 0) {
		if (is_corner(corner_id)) {
			break;
		}

		corner_id++;
	};

	// Step 2.2: Pick a "direction" to follow
	// Go to the right initially
	int dr = 0;
	int dc = 1;
	draw(0, 0, corner_id);

	// pick a new direction
	visited[0] = true;
	ring[0] = false;
	light_id current_id = list[corner_id].adjacent[0];
	visited[current_id] = true;
	ring[current_id] = true;
	Edge first_corner = {
		.row = 0,
       		.col = 0
	};

	int try = 1;

	do {
		// Start following the edge
		while (current_id != corner_id) {
			printf("standing at: %zu\n", current_id);
			row += dr;
			col += dc;
			draw(row, col, current_id);

			if (is_corner(current_id)) {
				// rotate 90 degrees clockwise
				printf("turning\n");
				rotate_90(&dr, &dc);
			}
			// find the next light on the "ring"
			for (size_t i = 0; i < 4; i++) {
				light_id next_id = list[current_id].adjacent[i];

				if (next_id == 0) {
					break;
				}
				
				if (visited[next_id]) {
					continue;
				}

				printf("checking -> %zu\n", next_id);

				if (is_corner(next_id) || is_edge(next_id)) {
					current_id = next_id;
					visited[next_id] = true;
				}
				
				ring[next_id] = true;
			}

		}
		printf("done with one iteration\n");

		// pick the next inner corner
		light_id prev_edge = grid[first_corner.row * ROW_LENGTH + first_corner.col + 1];
		light_id prev_edge_neighbour = grid[first_corner.row * ROW_LENGTH + first_corner.col + 2];

		printf("prev_edge: %zu, prev_edge_neighbour %zu\n", prev_edge, prev_edge_neighbour);

		bool found = false;
		for (size_t i = 0; i < 4; i++) {
			light_id next_id = list[prev_edge].adjacent[i];

			// it never fins the one
			if (ring[next_id] && !visited[next_id]) {
				printf("looking for a neighour too %zu\n", next_id);
				corner_id = next_id;
				
				for (size_t j = 0; j < 4; j++) {
					light_id neighbour = list[corner_id].adjacent[i];

					if (is_connected(neighbour, prev_edge_neighbour)) {
						printf("found the next node\n");
						current_id = neighbour;
						found = true;

						first_corner.row += 1;
						first_corner.col += 1;
						draw(first_corner.row, first_corner.col, corner_id);

						dr = 0;
						dc = 1;

						row = first_corner.row;
						col = first_corner.col;
						break;
					}
				}
			}
			if (found) break;
		}
	} while (try-- > 0);

	// FIXME: Remove before flight
	for (size_t row = 0; row < 10; row++) {
		for (size_t col = 0; col < 10; col++) {
			printf("%4zu, ", grid[row*ROW_LENGTH + col]);
		}
		printf("\n");
	}

	/*
	// Step 2.2: Use BFS to find the "rings" around the center
	Queue queue = {
		.i_head = 0,
		.i_tail = 0,
		.queue = { 0 }
	};

	Queue next_queue = {
		.i_head = 0,
		.i_tail = 0,
		.queue = { 0 }
	};

	visited[corner_id] = true;
	enqueue(&queue, corner_id);

	light_id last_visited = corner_id;
	// Draw the first corner on the grid at (0,0) (top-left) x_pos->left, y_pos->down
	draw(0, 0, corner_id);

	// Things of note:
	// - If we start at a corner, we have two directions to follow
	// 	- If we've drawn one ring, then the next light has to connect up to the previous ring
	// - If we pick one, eventually we'll end up at our starting location!
	// - If we run into a corner, there's only one unvisited edge
	// - We're done, when we connect back up to our initial corner
	// 
	// - The next "ring" starts from unvisited edge on the first vertex after the corner
	//
	// - Start each corner at the top-left location
	// - Follow each ring in a clock-wise manner
	// - At each corner, rotate 90 degrees
	// - Continue until we've wrapped around and we've connected up to our initial corner














	while (is_queue_not_empty(&queue)) {
		// Search each ring and only make a note of the connecting nodes, but don't visit them yet
		while (is_queue_not_empty(&queue)) {
			light_id current_id = dequeue(&queue);
			last_visited = current_id;	// the light visited last is the most central one

			if (ring[current_id] || is_edge(current_id) || is_corner(current_id)) {
				// Draw the rings one by one
				for (size_t i = 0; i < 4; i++) {
					light_id neighbour_id = list[current_id].adjacent[i];

					if (neighbour_id != 0 && !visited[neighbour_id]) {
						visited[neighbour_id] = true;
						enqueue(&queue, neighbour_id);
					}
				}
			} else {
				enqueue(&next_queue, current_id);
				visited[current_id] = false;
			}
		}

		// The unvisited lights from inside of the "ring" make up the next "ring"
		while (is_queue_not_empty(&next_queue)) {
			light_id id = dequeue(&next_queue); 
			if (id == 0) continue;
			enqueue(&queue, id);
			ring[id] = true;
		}
	}
	
	printf("last visited: %zu\n", last_visited);
	*/
	
	return 0;
}
