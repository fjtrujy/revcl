#ifndef VUC_IR_FRAGMENT_H
#define VUC_IR_FRAGMENT_H
namespace IR {
struct Fragment_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    explicit Fragment_Data(int k) : kind(k)
    {
    }
};
}
#endif
