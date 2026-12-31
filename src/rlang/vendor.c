#include "rlang.h"

extern uint64_t XXH3_64bits(const void*, size_t);

uint64_t (*r_xxh3_64bits)(const void*, size_t) = &XXH3_64bits;
