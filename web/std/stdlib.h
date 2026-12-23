#pragma once
inline int abs(int v) { return v < 0 ? -v : v; }
float strtof(const char *s, char **end);
double strtod(const char *s, char **end);
int atoi(const char *s);
