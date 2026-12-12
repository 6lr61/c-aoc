#include <stdio.h>

#define ARRAY_SIZE 2024
#define QUEUE_SIZE 2024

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

Light list[ARRAY_SIZE] = { 0 };		// adjacency list
bool visited[ARRAY_SIZE] = { 0 };	// BFS searched bitmap
Queue queue = {
	.i_head = 0,
	.i_tail = 0,
	.queue = { 0 }
};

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
void enqueue(light_id id)
{
	queue.i_tail = (queue.i_tail + 1) % QUEUE_SIZE;
	queue.queue[queue.i_tail] = id;
}

light_id dequeue()
{
	queue.i_head = (queue.i_head + 1) % QUEUE_SIZE;
	return queue.queue[queue.i_head];
}

bool is_queue_not_empty()
{
	return queue.i_head != queue.i_tail;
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
		size_t id = list[i].id;
		if (id == 0) break;
		size_t *ptr = list[i].adjacent;
		printf("ID: %ld -> %ld, %ld, %ld, %ld\n",
				id, *ptr, *(ptr+1), *(ptr+2), *(ptr+3));

		i++;
	}

	// Step 2: Solve the problem
	//
	// Step 2.1: Find a corner, any corner
	
	int corner_id = 1;
	while (list[corner_id].id != 0) {
		if (is_corner(corner_id)) {
			size_t *ptr = list[corner_id].adjacent;
			printf("Found corner: %ld -> %ld, %ld, %ld, %ld\n",
					list[corner_id].id, *ptr, *(ptr+1), *(ptr+2), *(ptr+3));
			break;
		}

		corner_id++;
	};

	// Step 2.2: BFS the edge 
	visited[corner_id] = true;
	enqueue(corner_id);	

	while (is_queue_not_empty()) {
		light_id current_id = dequeue();
		for (size_t i = 0; i < 4; i++) {
			light_id neighbour_id = list[current_id].adjacent[i];
			if (neighbour_id != 0 && !visited[neighbour_id]) {
				printf("visited light: %zu from %zu\n", neighbour_id, current_id);
				visited[neighbour_id] = true;
				enqueue(neighbour_id);
			}
		}
	}
	
	return 0;
}
