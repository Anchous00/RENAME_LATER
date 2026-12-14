#include "utils.h"

hash_t djb2( const void *ptr, size_t size )
{
    hash_t hash = 0xEDA;
    for (size_t i = 0; i < size; i++)
    {
        hash = ((hash << 5) + hash) + *((const unsigned char*)ptr + i);
    }

    return hash;
}

bool is_alpha( char c )
{
    return isalpha(c) || c == '_';
}
