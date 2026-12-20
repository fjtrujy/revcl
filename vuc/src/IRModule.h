#ifndef VUC_IR_MODULE_H
#define VUC_IR_MODULE_H
namespace IR {
struct Module_Data
{
    virtual void zzzzMakeRTTIWork()
    {
    }
    int kind;
    Module_Data() : kind(0)
    {
    }
};
}
#endif
