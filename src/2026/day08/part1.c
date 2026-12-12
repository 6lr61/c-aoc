#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 2048

void extend(char *password, int start, int length)
{
	int min_length = start + length;
	size_t seed_length = strlen(password);
	
	int N = 1;
	while (seed_length <= min_length) {
		for (int i = 0; i < N; i++) {
			password[seed_length + (N - 1) - i] = password[N - 1 + i];
		}
		seed_length += N++;
	}
}

int main()
{
	char password[MAX_LENGTH];
	int start, length;
	scanf("Seed: %s\n", password);
	scanf("Password start: %d\n", &start);
	scanf("Password length: %d\n", &length);
	printf("seed: %s, start: %d, length: %d\n", password, start, length);
	extend(password, start, length);
	printf("password: %.*s\n", length, password + start - 1);
}
