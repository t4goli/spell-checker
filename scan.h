#ifndef SCAN_H
#define SCAN_H
#include <stdbool.h>
#include "dict.h"

bool sf(const char *p, Dictionary *d);
bool ss(int f, const char *lb, Dictionary *d);
#endif
