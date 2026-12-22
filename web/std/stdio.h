#pragma once
#include <stddef.h>
// Knows %s, %d, %% and %.0f to %.3f
extern "C" int snprintf(char *out, size_t size, const char *format, ...);
