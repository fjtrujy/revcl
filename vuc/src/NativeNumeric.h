#ifndef VUC_NATIVE_NUMERIC_H
#define VUC_NATIVE_NUMERIC_H

// Native-only, checked numeric conversions. Decimal remains decimal even
// with leading zeroes; explicit 0x/0X prefixes select hexadecimal.
namespace NativeNumeric
{
bool ParseInt(const char *text, int &value);
bool ParseUInt(const char *text, unsigned &value);
bool ReadFloat(const char *&text, float &value, bool allowSuffix = false);
bool ParseFloat(const char *text, float &value, bool allowSuffix = false);
}
#endif
