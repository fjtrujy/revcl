#ifndef VUC_IR_FRAGMENTS_H
#define VUC_IR_FRAGMENTS_H
#include "IRKinds.h"
#include "IRFragment.h"
#include "MLGameString.h"
#include <cstddef>

namespace IR
{
struct Stmt_Data;
class FragImport_Data : public Fragment_Data
{
  public:
    MLGameString name;
    explicit FragImport_Data(const MLGameString &text)
        : Fragment_Data(IR::FragmentImport), name(text)
    {
    }
};
struct FragConstant_Data : Fragment_Data
{
    MLGameString name, value;
    FragConstant_Data(const MLGameString &n, const MLGameString &v)
        : Fragment_Data(IR::FragmentConstant), name(n), value(v)
    {
    }
};
struct FragFunction_Data : Fragment_Data
{
    MLGameString name;
    ASTNodeList<MLGameString> params;
    Stmt_Data *body;
    MLGameString exit;
    FragFunction_Data(const MLGameString &n, const ASTNodeList<MLGameString> &p,
                      Stmt_Data *const &b, const MLGameString &e)
        : Fragment_Data(IR::FragmentFunction), name(n), params(p), body(b), exit(e)
    {
    }
};
}
#endif
