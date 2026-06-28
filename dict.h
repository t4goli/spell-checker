#ifndef DICT_H
#define DICT_H
#include <stdbool.h>
#include <stddef.h>

// basic dictionary interface
typedef struct Dictionary Dictionary;
Dictionary *dl(const char *p);
bool dc(Dictionary *d, const char *w);
void df(Dictionary *d);
#endif
