// Native-only replacements for the historical glibc 2.3 conversion entry points.
#include <cstdlib>
#include <cerrno>
#include <climits>
extern "C" __attribute__((visibility("hidden"))) double __strtod_internal(const char *text, char **end, int)
{
    return std::strtod(text, end);
}
extern "C" __attribute__((visibility("hidden"))) long __strtol_internal(const char *text, char **end, int base, int)
{
    // The historical long is 32 bits even when the host uses LP64.
    long value = std::strtol(text, end, base);
    if (value > 2147483647L) { errno = ERANGE; return 2147483647L; }
    if (value < (-2147483647L - 1)) { errno = ERANGE; return -2147483647L - 1; }
    return value;
}

#include "CompilationStorage.h"

CompilationStorage *CompilationStorage::active = 0;
CompilationStorage::CompilationStorage()
{
    assert(!active);
    active = this;
}
CompilationStorage::~CompilationStorage()
{
    while (!allocations.empty()) {
        Allocation allocation = allocations.back();
        allocations.pop_back();
        allocation.destroy(allocation.object);
    }
    active = 0;
}
