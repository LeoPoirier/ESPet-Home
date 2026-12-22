// The few C and C++ library functions the pet uses, so that clang alone can build it for a browser.
#pragma once
#include <stddef.h>
extern "C" {
void *memcpy(void *to, const void *from, size_t n);
void *memset(void *to, int value, size_t n);
void *memmove(void *to, const void *from, size_t n);
size_t strlen(const char *s);
int strcmp(const char *a, const char *b);
const char *strstr(const char *s, const char *what);
}
