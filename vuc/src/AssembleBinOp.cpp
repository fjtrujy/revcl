// Byte-exact VUC binary operation dispatch, 0x0805a3f0.
#include "MLGameString.h"
namespace IR {
struct Register {
    MLGameString name;
    unsigned channels;
};
struct Expr_Data;
struct Type_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
};
}
struct InstructionList;
IR::Type_Data *GetOpType(IR::Expr_Data *);
IR::Register AssembleBinOpInt(const IR::Register &, IR::Expr_Data *, InstructionList &);
IR::Register AssembleBinOpFloat4(const IR::Register &, IR::Expr_Data *, InstructionList &);

IR::Register AssembleBinOp(const IR::Register &target,
                            IR::Expr_Data *expr,
                            InstructionList &instructions)
{
    const int code = GetOpType(expr)->kind;
    if (code == 3)
        return AssembleBinOpFloat4(target, expr, instructions);
    if (code == 4)
        return AssembleBinOpFloat4(target, expr, instructions);
    if (code == 2)
        return AssembleBinOpInt(target, expr, instructions);
    if (__builtin_expect(code == 1, 0))
        return AssembleBinOpInt(target, expr, instructions);
    return target;
}
