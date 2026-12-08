
#ifndef LEVEL_H
#define LEVEL_H
#include <stddef.h>
#include "types.h"
int  level_init(char *err, size_t errsz);
int  level_count(void);
int  level_parse_file(const char *path, GameState *out, char *err, size_t errsz);
int  level_load(int index, GameState *out, char *err, size_t errsz);

const char *level_dir(void);

#endif 
