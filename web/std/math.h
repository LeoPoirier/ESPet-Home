#pragma once
#define NAN __builtin_nanf("")
#define JS(name) __attribute__((import_module("math"), import_name(name)))
extern "C" {
JS("sin") float sinf(float);
JS("cos") float cosf(float);
JS("exp") float expf(float);
}
inline float sqrtf(float v) { return __builtin_sqrtf(v); }
inline float floorf(float v) { return __builtin_floorf(v); }
inline float fabsf(float v) { return __builtin_fabsf(v); }
inline float fmodf(float a, float b) { return a - b * __builtin_truncf(a / b); }
namespace std { inline bool isnan(float v) { return v != v; } }
