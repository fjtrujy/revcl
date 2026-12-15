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
    FragConstant_Data(const MLGameString &constantName, const MLGameString &constantValue)
        : Fragment_Data(IR::FragmentConstant), name(constantName), value(constantValue)
    {
    }
};
struct FragFunction_Data : Fragment_Data
{
    MLGameString name;
    ASTNodeList<MLGameString> params;
    Stmt_Data *body;
    MLGameString exit;
    FragFunction_Data(const MLGameString &functionName, const ASTNodeList<MLGameString> &parameters,
                      Stmt_Data *const &functionBody, const MLGameString &exitLabel)
        : Fragment_Data(IR::FragmentFunction), name(functionName), params(parameters),
          body(functionBody), exit(exitLabel)
    {
    }
};
} // namespace IR
#endif
