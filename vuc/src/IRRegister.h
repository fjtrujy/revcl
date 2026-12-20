#ifndef VUC_IR_REGISTER_H
#define VUC_IR_REGISTER_H
#include "MLGameString.h"
namespace IR
{
struct Register
{
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &registerName, unsigned channelMask)
        : name(registerName), channels(channelMask)
    {
    }
    Register(const MLTempString &registerName, unsigned channelMask)
        : name(registerName), channels(channelMask)
    {
    }
    Register(const char *registerName, unsigned channelMask)
        : name(registerName, false), channels(channelMask)
    {
    }
};
} // namespace IR
#endif
