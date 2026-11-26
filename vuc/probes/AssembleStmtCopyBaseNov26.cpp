// Provisional original statement assembler (0x08054720).
// Historical match-only candidate; original extent, not runtime-validated.
// Copy construction delegates to the genuine IR expression base copy.
#include "../src/MLGameString.h"
#include "../src/ASTNodeList.h"
#include <vector>
struct AsmVariable;
namespace IR {
struct Type_Data;
struct Expr_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    explicit Expr_Data(int k=0):kind(k) {}
};
struct ConstExpr_Data : Expr_Data {
    Type_Data *type;
    Expr_Data *expr;
    ConstExpr_Data(const ConstExpr_Data &c):Expr_Data(c),type(c.type),expr(c.expr) {}
};
struct Register {
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &n,unsigned c):name(n),channels(c) {}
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
struct Do_Data : Stmt_Data { Expr_Data *condition; Stmt_Data *body; MLGameString exit; int line; };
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
void Assemble(IR::Stmt_Data *stmt,InstructionList &out)
{
    using namespace IR;
    if (stmt->kind==7) {
        If_Data *s=static_cast<If_Data *>(stmt);
        if (s->condition->kind==6) {
            out.AddLineComment(s->line);
            MLGameString temp=InstructionList::GenTmp("tmp");
        Register target(temp,0);
            Register condition=Assemble(target,new ConstExpr_Data(*static_cast<ConstExpr_Data *>(s->condition)),out);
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
            MLGameString temp=InstructionList::GenTmp("tmp");
        Register target(temp,0);
            Register condition=AssembleExprReg(target,s->condition,out,15);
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
        MLGameString temp=InstructionList::GenTmp("tmp");
        Register target(temp,0);
        Register condition=Assemble(target,s->condition,out);
        out.AddB("ibne %s, vi00, %s",condition.name.c_str(),start.c_str());
        out.AddL(exit);
    } else if (stmt->kind==5) {
        For_Data *s=static_cast<For_Data *>(stmt);
        const MLGameString &exit=s->exit;
        out.AddLineComment(s->line);
        if (s->initial) Assemble(s->initial,out);
        MLGameString start=InstructionList::GenLabel("FOR_START");
        out.AddL(start);
        if (s->condition) {
            MLGameString temp=InstructionList::GenTmp("tmp");
        Register target(temp,0);
            Register condition=Assemble(target,s->condition,out);
            out.AddB("ibeq %s, vi00, %s",condition.name.c_str(),exit.c_str());
        }
        Assemble(s->body,out);
        if (s->step) Assemble(s->step,out);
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
        MLGameString temp=InstructionList::GenTmp("dud_ret_val");
        Register target(temp,0);
        AssembleFunCall(info,target,name,args,out);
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
