#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stddef.h>
#include <ctype.h>

typedef uint64_t hash_t;

uint64_t djb2( const void *ptr, size_t size );
bool is_alpha( char c );

#endif
