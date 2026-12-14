#ifndef VUC_IRCALLINFO_H
#define VUC_IRCALLINFO_H
#include "ASTNodeList.h"
namespace IR {
struct Expr_Data;
struct FunCallInfo
{
    bool registerReturn;
    ASTNodeList<bool> format;
    ASTNodeList<unsigned> parameterFlags;
    FunCallInfo(bool r, const ASTNodeList<bool> &f, const ASTNodeList<unsigned> &p)
        : registerReturn(r), format(f), parameterFlags(p)
    {
    }
};
}
#endif
