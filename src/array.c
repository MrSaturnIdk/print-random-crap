/**
 * One helper for arrays
 * I don't wanna clog my main file
 */

#include "array.h"

#include <stdarg.h>
#include <stddef.h>
#include <string.h>

int findIndexOfString(const char* array[], size_t len, const char* item) {
	size_t i;

	for (i = 0; i < len; ++i) {
		if (!strcmp(array[i], item)) {
			return (int)i;
		}
	}
	return -1;
}
void strarrcpy(const char* array[], size_t size, ...) {
	va_list args;
	size_t i;

	va_start(args, size);
	for (i = 0; i < size; ++i) {
		array[i] = va_arg(args, char*);
	}
	va_end(args);
}
