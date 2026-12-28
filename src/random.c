/** Helper functions for making random stuff (source) */

#include "random.h"

#ifndef _WIN32
#include <stddef.h>
#include <stdio.h>
#endif
#include <stdlib.h>
#include <time.h>

/**
 * 0 = Success
 * 1 = Fail
 */
static int initSeed(void) {
	time_t now;
#	ifndef _WIN32
	/* Attempt /dev/urandom read first on Unix */
	FILE* urandom;
	size_t count;
	unsigned seed;

	urandom = fopen("/dev/urandom", "r");
	count = 0;
	if (urandom) {
		count = fread(&seed, sizeof(seed), 1, urandom);
		fclose(urandom);
	}
	if (count) {
		srand(seed);
		return 0;
	}
#	endif
	now = time(NULL);
	if (now == (time_t)-1) {
		return 1;
	}
	srand((unsigned)now);
	return 0;
}

/** For use */
int getRandomInt(int min, int max) {
	int range, random;

	static int needsInit = 1;

	if (needsInit) {
		int result;

		result = initSeed();
		if (result) {
			return -1;
		}
		needsInit = 0;
	}

	range = max - min + 1;
	random = rand() % range;
	return random + min;
}
char getRandomAsciiChar(int whitespace) {
	int character;
	switch (whitespace) {
		case 1: {
			character = getRandomInt(33, 126);
			break;
		}
		case 2: {
			character = 30;
			break;
		}
		default: {
			character = getRandomInt(30, 126);
			break;
		}
	}

	switch (character) {
		case -1: {
			return '\0';
		}
		case 30: {
			return '\n';
		}
		case 31: {
			return '\t';
		}
		default: {
			return (char)character;
		}
	}
}
