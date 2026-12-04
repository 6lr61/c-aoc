#include <stdio.h>
#include <stdlib.h>

int main()
{
	char *line = NULL;
	size_t bufsize = 0;
	size_t length = 0;
	unsigned long sum = 0;
	while ((length = getline(&line, &bufsize, stdin)) != -1) {
		if (line[length-1] == '\n') length--; // skip trailing newlines

		// try to find the largest subsequence,
		// that repeats and covers the entire barcode

		// rgbrgbrgbr

		// check every subsequence, from 1 to length
		for (int sub_length = 1; sub_length <= length; sub_length++) {
			bool all_equal = true;
			// for every character in the subsequence
			for (size_t i = 0; i < sub_length; i++) {
				char instruction = line[i];
				char previous_wildcard = '?';
				all_equal = true;
				// check that every repetition is equal
				for (int repetition = 1; repetition < length / sub_length + 1; repetition++) {
					if (i + sub_length * repetition >= length) {
						break;
					}

					char next_instruction = line[i + sub_length * repetition];	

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
				sum += sub_length;
				break;
			}
		}
	}

	printf("sum: %ld\n", sum);

	return 0;
}
