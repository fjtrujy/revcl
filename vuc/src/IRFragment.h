#ifndef VUC_IR_FRAGMENT_H
#define VUC_IR_FRAGMENT_H
#include "IRKinds.h"
namespace IR {
struct Fragment_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    FragmentKind kind;
    explicit Fragment_Data(int fragmentKind) : kind(static_cast<FragmentKind>(fragmentKind))
    {
    }
};
}
#endif
