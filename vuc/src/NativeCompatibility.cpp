// Native-only replacements for the historical glibc 2.3 conversion entry points.
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cfloat>
#include <cmath>
#include <cctype>
#include "NativeNumeric.h"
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

namespace NativeNumeric
{
static const char *SkipSpaces(const char *text)
{
    while (std::isspace(static_cast<unsigned char>(*text))) ++text;
    return text;
}

static int IntegerBase(const char *text)
{
    text = SkipSpaces(text);
    if (*text == '+' || *text == '-') ++text;
    return text[0] == '0' && (text[1] == 'x' || text[1] == 'X') ? 16 : 10;
}

bool ParseInt(const char *text, int &value)
{
    if (!text) return false;
    char *end = 0;
    errno = 0;
    const long parsed = std::strtol(text, &end, IntegerBase(text));
    if (end == text || errno == ERANGE || parsed < INT_MIN || parsed > INT_MAX || *SkipSpaces(end))
        return false;
    value = static_cast<int>(parsed);
    return true;
}

bool ParseUInt(const char *text, unsigned &value)
{
    if (!text || *SkipSpaces(text) == '-') return false;
    char *end = 0;
    errno = 0;
    const unsigned long parsed = std::strtoul(text, &end, IntegerBase(text));
    if (end == text || errno == ERANGE || parsed > UINT_MAX || *SkipSpaces(end)) return false;
    value = static_cast<unsigned>(parsed);
    return true;
}

bool ReadFloat(const char *&text, float &value, bool allowSuffix)
{
    if (!text) return false;
    char *end = 0;
    const double parsed = std::strtod(text, &end);
    // Underflow to zero or a subnormal is permitted. Non-finite values and
    // values outside the float range cannot be emitted as VU literals.
    if (end == text || !std::isfinite(parsed) || parsed > FLT_MAX || parsed < -FLT_MAX)
        return false;
    if (allowSuffix && *end == 'f') ++end;
    value = static_cast<float>(parsed);
    text = SkipSpaces(end);
    return true;
}

bool ParseFloat(const char *text, float &value, bool allowSuffix)
{
    float parsed;
    if (!ReadFloat(text, parsed, allowSuffix) || *text) return false;
    value = parsed;
    return true;
}
} // namespace NativeNumeric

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
