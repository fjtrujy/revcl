#ifndef VUC_IRCALLINFO_H
#define VUC_IRCALLINFO_H
#include "ASTNodeList.h"
namespace IR
{
struct Expr_Data;
struct FunCallInfo
{
    bool registerReturn;
    ASTNodeList<bool> format;
    ASTNodeList<unsigned> parameterFlags;
    FunCallInfo(bool hasRegisterReturn, const ASTNodeList<bool> &argumentFormats,
                const ASTNodeList<unsigned> &argumentFlags)
        : registerReturn(hasRegisterReturn), format(argumentFormats), parameterFlags(argumentFlags)
    {
    }
};
} // namespace IR
#endif
