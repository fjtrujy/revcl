#ifndef VUC_IR_MODULES_H
#define VUC_IR_MODULES_H
#include "IRModule.h"
#include "ASTNodeList.h"
#include "IRFragment.h"
namespace IR {
struct OrdModule_Data : Module_Data
{
    ASTNodeList<Fragment_Data *> fragments;
    explicit OrdModule_Data(const ASTNodeList<Fragment_Data *> &items)
        : Module_Data(), fragments(items)
    {
    }
};
}
#endif
