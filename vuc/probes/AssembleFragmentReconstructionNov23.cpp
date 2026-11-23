// Experimental, source-level reconstruction of the three VUC IR fragment kinds.
// This deliberately uses real C++03 object layout and string/assembler APIs.
#include "MLGameString.h"
#include "ASTNodeList.h"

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
    switch (fragment->kind) {
    case 0:
        instructions.Add(".include \"%s.i\"", fragment->name.c_str());
        break;
    case 1: {
        IR::AssignmentFragment_Data *assignment =
            static_cast<IR::AssignmentFragment_Data *>(fragment);
        instructions.Add("%s .assign %s",
                         assignment->name.c_str(),
                         assignment->value.c_str());
        break;
    }
    case 2: {
        IR::MacroFragment_Data *macro =
            static_cast<IR::MacroFragment_Data *>(fragment);
        if (!macro->body)
            break;
        MLTempString space(" ");
        MLTempString prefix(".macro ");
        MLTempString name("%s%s", prefix.text, macro->name.c_str());
        MLTempString line = name + space;
        for (int i = 0; i < macro->parameters.length; ++i) {
            MLTempString parameter("%s%s",
                                   macro->parameters.entries[i].c_str(),
                                   " ");
            line += parameter;
        }
        instructions.Add(line.text);
        Assemble(macro->body, instructions);
        instructions.AddL(macro->endingLabel);
        instructions.Add(".endm");
        break;
    }
    }
}
