// Experimental, source-level reconstruction of the three VUC IR fragment kinds.
// This deliberately uses real C++03 object layout and string/assembler APIs.
#include "../src/MLGameString.h"
#include "../src/ASTNodeList.h"

class InstructionList {
public:
    void Add(const char *format, ...);
    void AddL(const MLGameString &name);
};

namespace IR {
struct Stmt_Data;
struct Fragment_Data {
    virtual ~Fragment_Data();
    int kind;
    MLGameString name;
};
struct AssignmentFragment_Data : Fragment_Data {
    MLGameString value;
};
struct MacroFragment_Data : Fragment_Data {
    ASTNodeList<MLGameString> parameters;
    Stmt_Data *body;
    MLGameString endingLabel;
};
}
void Assemble(IR::Stmt_Data *statement, InstructionList &instructions);

void Assemble(IR::Fragment_Data *fragment, InstructionList &instructions)
{
    if (fragment->kind == 2) {
    {
        IR::MacroFragment_Data *macro =
            static_cast<IR::MacroFragment_Data *>(fragment);
        const ASTNodeList<MLGameString> &parameters = macro->parameters;
        IR::Stmt_Data * const &statement = macro->body;
        const MLGameString &endingLabel = macro->endingLabel;
        const MLGameString &macroName = macro->name;
        if (!statement)
            return;
        MLTempString space(" ");
        MLTempString prefix(".macro ");
        MLTempString line = MLTempString("%s%s", prefix.text, macroName.c_str()) + space;
        for (int i = 0; i < parameters.length; ++i) {
            MLTempString parameter("%s%s",
                                   parameters.entries[i].c_str(),
                                   " ");
            line += parameter;
        }
        instructions.Add(line.text);
        Assemble(statement, instructions);
        instructions.AddL(endingLabel);
        instructions.Add(".endm");
        return;
    }
    }
    if (fragment->kind == 1) {
    {
        IR::AssignmentFragment_Data *assignment =
            static_cast<IR::AssignmentFragment_Data *>(fragment);
        const MLGameString &name=assignment->name;
        const MLGameString &value=assignment->value;
        instructions.Add("%s .assign %s",name.c_str(),value.c_str());
        return;
    }
    }
    if (fragment->kind == 0) {

        instructions.Add(".include \"%s.i\"", fragment->name.c_str());
        return;
    }
}
