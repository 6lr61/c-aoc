#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
	char *input = NULL;
	size_t bufsize = 0;
	size_t input_length = 0;
	
	size_t string_length = 0;
	size_t string_allocation = 16;
	char *string = malloc(16);

	// remove all of the newlines from the input
	while ((input_length = getline(&input, &bufsize, stdin)) != -1) {
		if (input[input_length-1] == '\n') input_length--; // skip trailing newlines
		
		if (string_allocation < string_length + input_length) {
			string_allocation *= 2;
			string = realloc(string, string_allocation);
		}

		memcpy(string + string_length, input, input_length);
		string_length += input_length;
	}

	// try to find the largest subsequence,
	// that repeats and covers the entire barcode

	// check every subsequence, from 1 to length
	for (int sub_length = 1; sub_length <= string_length; sub_length++) {
		bool all_equal = true;
		// for every character in the subsequence
		for (size_t i = 0; i < sub_length; i++) {
			char instruction = string[i];
			char previous_wildcard = '?';
			all_equal = true;
			// check that every repetition is equal
			for (int repetition = 1; repetition < string_length / sub_length + 1; repetition++) {
				if (i + sub_length * repetition >= string_length) {
					break;
				}

				char next_instruction = string[i + sub_length * repetition];	

				// allow for ?
				if (instruction == '?') {
					// if we haven't found a match before, make a note and continue
					if (previous_wildcard == '?') {
						previous_wildcard = next_instruction;
						continue;
					}
					
					// if we have found something, check that it's matching again
					// or it doesn't have to match anything
					if (next_instruction == previous_wildcard || next_instruction == '?') {
						continue;
					}
				}

				if (instruction != next_instruction && next_instruction != '?') {
					all_equal = false;
					break;
				}
			}

			if (!all_equal) break;
		}
		if (all_equal) {
			printf("length: %d\n", sub_length);
			break;
		}
	}

	return 0;
}
