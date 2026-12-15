#include "MLGameString.h"
#include "MLHashTable.h"
#include "MLHashFunGameString.h"
#include <cstring>

unsigned MLHashFun<const char *>::Hash(const char *const &value)
{
    unsigned hash = 0;
    const char *first = value;
    const char *last = first + strlen(first);
    while (first < last) {
        for (int remainingRotations = 2; remainingRotations >= 0; --remainingRotations) {
            unsigned char bit = hash & 1;
            hash >>= 1;
            if (bit)
                hash |= 0x80000000u;
        }
        hash += (signed char)*first;
        ++first;
    }
    return hash;
}

bool MLHashFun<const char *>::IsEqual(const char * const &lhs,
                                      const char * const &rhs)
{
    return strcmp(lhs, rhs) == 0;
}
