#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
	OP_NOP,		// press nothing
	OP_APPEND,	// [A]
	OP_REPLACE,	// [A->B]
	OP_MULTIPLY,	// [*A]
	OP_DIVIDE,	// [/A]
	OP_TO_OCTAL,	// [oct]
	OP_BACKSPACE	// [bksp]
} Operand;

typedef struct {
	Operand op;
	int a;
	int b;
} Button;

Button buttons[16];
size_t n_buttons = 0;
bool reachable[10000] = { false };

int replace(int number, int a, int b)
{
	int new_number = 0;
	int place_value = 1;
	
	do {
		int last_digit = number % 10;

		if (last_digit == a) {
			// replace it with b
			new_number += b * place_value;
		} else {
			// put it back
			new_number += last_digit * place_value;
		}

		place_value *= 10;
	} while ((number /= 10) != 0);

	return new_number;
}

int to_octal(int number)
{
	int new_number = 0;
	int place_value = 1;
	
	do {
		int last_digit = number % 8;
		new_number += last_digit * place_value;
		place_value *= 10;
	} while ((number /= 8) != 0);

	return new_number;
}

int dispatch(int display, Button *button)
{
	switch (button->op) {
		case OP_NOP:
			return display;
		case OP_APPEND:
			return display * 10 + button->a;
		case OP_REPLACE:
			return replace(display, button->a, button->b);
		case OP_MULTIPLY:
			return display * button->a;
		case OP_DIVIDE:
			return display / button->a;
		case OP_TO_OCTAL:
			return to_octal(display);
		case OP_BACKSPACE:
			return display / 10;
		default:
			return display;
	}
}

void search(int value) {
	// if the value is too large, drop it
	if (value > 9999) return;

	// if we've already been down this path, return
	if (reachable[value] == true) return;

	reachable[value] = true;	// make a note that we've been here before

	// loop over all of the possible buttons, and press each one in turn
	for (size_t i = 0; i < n_buttons; i++) {
		int new_value = dispatch(value, &buttons[i]);
		search(new_value);
	}
}

int main()
{
	// Step 1: Parse the input and record the unusual buttons
	char str[64];
	int n;

	// add the no button press "button"
	// buttons[n_buttons++].op = OP_NOP;

	while ((n = scanf("%s ", str)) != EOF) {
		// eat the initial [
		char *ptr = str + 1;
		char c = *ptr;

		// do something with the content inside the square brackets
		if (isdigit(c)) {
			// [A]	append
			// [A->B]	replace
			int a, b, n = sscanf(ptr, "%d->%d", &a, &b);
			if (n == 2) {
				buttons[n_buttons].op = OP_REPLACE;
				buttons[n_buttons].a = a;
				buttons[n_buttons++].b = b;
			} else {
				buttons[n_buttons].op = OP_APPEND;
				buttons[n_buttons++].a = a;
			}
		} else if (c == '*') {
			// [*A]	multiply
			ptr++;
			int a = atoi(ptr);
			buttons[n_buttons].op = OP_MULTIPLY;
			buttons[n_buttons++].a = a;
		} else if (c == '/') {
			// [/A]	divide
			ptr++;
			int a = atoi(ptr);
			buttons[n_buttons].op = OP_DIVIDE;
			buttons[n_buttons++].a = a;
		} else if (c == 'o') {
			// [oct]	to_octal
			buttons[n_buttons++].op = OP_TO_OCTAL;
		} else if (c == 'b') {
			// [bksp]	divide by 10
			buttons[n_buttons++].op = OP_BACKSPACE;
		} else {
			printf("invalid character: %c\n", c);
			exit(-1);
		}
	}

	// Step 2: Make the buttons do something

	// Step 3: Try all button combinations
	// Limitation: No number larger than 9999
	search(0);

	// Step 4: Sum all of the distinct numbers
	unsigned long sum = 0;
	for (size_t i = 0; i < 10000; i++) {
		if (reachable[i]) {
			sum += i;
		}
	}

	printf("sum: %lu\n", sum);

	return 0;
}
