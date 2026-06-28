#ifndef WALKER_H
#define WALKER_H
#include <stdbool.h>
#include "dict.h"
// walk files and dirs
void wp(const char *p,const char *sx,Dictionary *d,bool *hu,bool *he);
#endif
