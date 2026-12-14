#ifndef VUC_IR_REGISTER_H
#define VUC_IR_REGISTER_H
#include "MLGameString.h"
namespace IR {
struct Register
{
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &n, unsigned c) : name(n), channels(c)
    {
    }
    Register(const MLTempString &n, unsigned c) : name(n), channels(c)
    {
    }
    Register(const char *n, unsigned c) : name(n, false), channels(c)
    {
    }
};
}
#endif
