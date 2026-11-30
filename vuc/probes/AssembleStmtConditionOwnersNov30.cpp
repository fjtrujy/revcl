// Historical diagnostic: both runtime condition arms share original stack slots.
// One byte longer than the original; no strict byte-match credit.
#include "../src/MLGameString.h"
#include "../src/ASTNodeList.h"
#include <vector>
struct AsmVariable;
namespace IR {
template<class T> struct Ref {
    T *ptr;
    Ref(T *p=0):ptr(p) {}
    operator T *() const { return ptr; }
    T *const &Get() const { return ptr; }
    T *operator->() const { return ptr; }
    Ref &operator=(T *p) { ptr=p; return *this; }
};

struct Type_Data;
struct Expr_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Expr_Data(int k=0):kind(k) {}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(Type_Data *const &t,Expr_Data *const &e):Expr_Data(6),type(t),expr(e) {}
};
struct Register {
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &n,const unsigned &c):name(n),channels(c) {}
};
struct FunCallInfo {
    bool registerReturn;
    ASTNodeList<unsigned char> format;
    ASTNodeList<unsigned> parameterFlags;
};
struct Stmt_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct Asm_Data : Stmt_Data { MLGameString text; std::vector<AsmVariable> variables; int line; };
struct Seq_Data : Stmt_Data { Stmt_Data *first,*second; };
struct Jump_Data : Stmt_Data { MLGameString label; int line; };
struct FunCallStmt_Data : Stmt_Data {
    MLGameString name;
    ASTNodeList<Expr_Data *> args;
    FunCallInfo info;
    int line;
};
struct Assign_Data : Stmt_Data { Expr_Data *left,*right; int line; };
struct For_Data : Stmt_Data {
    Stmt_Data *initial;
    Expr_Data *condition;
    Stmt_Data *step,*body;
    MLGameString exit;
    int line;
};
struct Do_Data : Stmt_Data { Ref<Expr_Data> condition; Stmt_Data *body; MLGameString exit; int line; };
struct If_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body,*otherwise; int line; };
}
class InstructionList {
public:
    static MLGameString GenTmp(const char *);
    static MLGameString GenLabel(const char *);
    void Add(const char *,...);
    void AddB(const char *,...);
    void AddL(const MLGameString &);
    void AddLineComment(int);
};
void GenInlineAsm(MLGameString &,std::vector<AsmVariable> &,InstructionList &);
void AssembleAssign(IR::Stmt_Data *,InstructionList &);
IR::Register Assemble(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register AssembleExprReg(const IR::Register &,IR::Expr_Data *,InstructionList &,int);
IR::Register AssembleFunCall(const IR::FunCallInfo &,const IR::Register &,const MLGameString &,ASTNodeList<IR::Expr_Data *> &,InstructionList &);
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
void Assemble(IR::Stmt_Data *,InstructionList &);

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

static inline __attribute__((always_inline)) IR::ConstExpr_Data *CloneConstant(IR::Expr_Data *expr)
{
    using namespace IR;
    return new ConstExpr_Data(static_cast<ConstExpr_Data *>(expr)->type,
        static_cast<ConstExpr_Data *>(expr)->expr);
}
static inline __attribute__((always_inline)) IR::Register AssembleDoCondition(const IR::Do_Data &obj,InstructionList &out)
{
    const IR::Do_Data *s=&obj;
    const IR::Register &target=IR::Register(InstructionList::GenTmp("tmp"),0);
    const IR::Register result=Assemble(target,s->condition,out);
    return result;
}
static inline __attribute__((always_inline)) IR::Register AssembleRuntimeCondition(const IR::If_Data &obj,InstructionList &out)
{
    const IR::If_Data *s=&obj;
    IR::Expr_Data *conditionExpr=s->condition;
    IR::Register target(InstructionList::GenTmp("tmp"),0);
    const IR::Register result=AssembleExprReg(target,conditionExpr,out,15);
    return result;
}
void Assemble(IR::Stmt_Data *stmt,InstructionList &out)
{
    using namespace IR;
    if (stmt->kind==7) {
        If_Data *s=static_cast<If_Data *>(stmt);
        Expr_Data *conditionExpr=s->condition;
        if (conditionExpr->kind==6) {
            out.AddLineComment(s->line);
            Register target(InstructionList::GenTmp("tmp"),0);
            Register condition=Assemble(target,CloneConstant(conditionExpr),out);
            out.Add(".aif %s NE 0",condition.name.c_str());
            Assemble(s->body,out);
            if (s->otherwise) {
                out.Add(".aelse");
                Assemble(s->otherwise,out);
            }
            out.Add(".aendi");
        } else {
            out.AddLineComment(s->line);
            MLGameString otherwise=InstructionList::GenLabel("ELSE_BRANCH");
            MLGameString finish=InstructionList::GenLabel("END_IF");
            const Register &condition=AssembleRuntimeCondition(*s,out);
            out.AddB("ibeq %s, vi00, %s",condition.name.c_str(),otherwise.c_str());
            Assemble(s->body,out);
            if (s->otherwise) out.AddB("b %s",finish.c_str());
            out.AddL(otherwise);
            if (s->otherwise) {
                Assemble(s->otherwise,out);
                out.AddL(finish);
            }
        }
    } else if (stmt->kind==6) {
        Do_Data *s=static_cast<Do_Data *>(stmt);
        const MLGameString &exit=s->exit;
        out.AddLineComment(s->line);
        MLGameString start=InstructionList::GenLabel("DO_START");
        out.AddL(start);
        Assemble(s->body,out);
        out.AddLineComment(s->line);
        const Register &condition=AssembleDoCondition(*s,out);
        out.AddB("ibne %s, vi00, %s",condition.name.c_str(),start.c_str());
        out.AddL(exit);
    } else if (stmt->kind==5) {
        For_Data *s=static_cast<For_Data *>(stmt);
        const MLGameString &exit=s->exit;
        out.AddLineComment(s->line);
        Stmt_Data *initialStmt=s->initial;
        if (__builtin_expect(initialStmt!=0,0)) Assemble(initialStmt,out);
        MLGameString start=InstructionList::GenLabel("FOR_START");
        out.AddL(start);
        if (__builtin_expect(s->condition!=0,0)) {
            {
                const Register &condition=Assemble(Register(InstructionList::GenTmp("tmp"),0),s->condition,out);
                const MLGameString &conditionName=condition.name;
                out.AddB("ibeq %s, vi00, %s",conditionName.c_str(),exit.c_str());
            }
        }
        Assemble(s->body,out);
        if (__builtin_expect(s->step!=0,0)) Assemble(s->step,out);
        out.AddB("b %s",start.c_str());
        out.AddL(exit);
    } else if (stmt->kind==4) {
        Assign_Data *s=static_cast<Assign_Data *>(stmt);
        out.AddLineComment(s->line);
        AssembleAssign(stmt,out);
    } else if (stmt->kind==3) {
        FunCallStmt_Data *s=static_cast<FunCallStmt_Data *>(stmt);
        const MLGameString &name=s->name;
        ASTNodeList<Expr_Data *> &args=s->args;
        const FunCallInfo &info=s->info;
        out.AddLineComment(s->line);
        AssembleFunCall(info,Register(InstructionList::GenTmp("dud_ret_val"),0),name,args,out);
    } else if (stmt->kind==2) {
        Jump_Data *s=static_cast<Jump_Data *>(stmt);
        const MLGameString &label=s->label;
        out.AddLineComment(s->line);
        out.Add("b %s",label.c_str());
    } else if (stmt->kind==1) {
        Seq_Data *s=static_cast<Seq_Data *>(stmt);
        Assemble(s->first,out);
        Assemble(s->second,out);
    } else if (stmt->kind==0) {
        Asm_Data *s=static_cast<Asm_Data *>(stmt);
        MLGameString &text=s->text;
        std::vector<AsmVariable> &variables=s->variables;
        out.AddLineComment(s->line);
        GenInlineAsm(text,variables,out);
    }
}
