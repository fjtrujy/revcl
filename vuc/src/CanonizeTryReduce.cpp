// Historical match-only reconstruction of both constant-expression reducers.
// The recovered IR class layout remains provisional.
#include "MLHashTable.h"
#include "MLHashFunGameString.h"
#include <cctype>
#include <cstdlib>

namespace IR {
struct Operator_Data { unsigned vt; unsigned code; };
struct Expr_Data {
    unsigned vt;
    unsigned kind;
    Operator_Data *op;
    Expr_Data *lhs;
    Expr_Data *rhs;
};
}
extern MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> localEnv;
extern MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513> globalEnv;
extern "C" long __strtol_internal(const char*, char**, int, int);
template<class T> bool ReduceBinOp(IR::Operator_Data*,const T&,const T&,T&);

template<class T>
bool Canonize_TryReduceExpr(IR::Expr_Data *expr,T &out)
{
    switch(expr->kind) {
    case 5: {
        T left=0,right=0;
        T accepted=0;
        if(Canonize_TryReduceExpr(expr->lhs,left) &&
           Canonize_TryReduceExpr(expr->rhs,right) &&
           ReduceBinOp(expr->op,left,right,out))
            accepted=1;
        return accepted & 1;
    }
    case 6: {
        IR::Expr_Data *child=expr->lhs;
        if(child->kind!=7) return Canonize_TryReduceExpr(child,out);
        MLGameString name(*(MLGameString*)&child->op);
        for (;;) {
            MLGameString *value=localEnv.FindPtr(name);
            if (!value) break;
            name=*value;
        }
        for (;;) {
            MLGameString *value=globalEnv.FindPtr(name);
            if (!value) break;
            name=*value;
        }
        if (std::isdigit(name.c_str()[0])) {
            out=(T)__strtol_internal(name.c_str(),0,10,0);
            return true;
        }
        break;
    }
    }
    return false;
}

template bool Canonize_TryReduceExpr<unsigned>(IR::Expr_Data*,unsigned&);
template bool Canonize_TryReduceExpr<int>(IR::Expr_Data*,int&);
