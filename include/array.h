/** The header file for array helpers */

#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>

int findIndexOfString(const char* array[], size_t len, const char* item);
void strarrcpy(const char* array[], size_t size, ...);

#endif
