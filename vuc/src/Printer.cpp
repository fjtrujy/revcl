// Exact statement printer (0x0805b7e0), with genuine lvalue and call printer predecessors.
#include "MLGameString.h"
#include <iostream>
template<class T> struct ASTNodeList { int length,capacity; T *entries; T &operator[](int i) { return entries[i]; } };
struct ASTDecl; struct ASTStmt;
struct SymbolTableEntry;
struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode {
    int kind;
    unsigned exprFields[4];
};
struct ASTLValExpr : ASTExpr {
    int lvalueKind;
    SymbolTableEntry *entry;
};

// Original diagnostic stack layout; storage growth retains its previous size.
struct MatchStack {
    int length,capacity;
    ASTNode **entries;
    void Resize(int expanded) {
        int previous=length;
        ASTNode **old=entries;
        entries=new ASTNode *[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(ASTNode *));
        capacity=expanded;
        length=previous;
    }
    void Add(ASTNode *const &node) {
        if (length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=node;
    }
    void Pop() { if (length>0) --length; }
};
extern MatchStack matchStack;
struct ScopedNode {
    explicit ScopedNode(ASTNode *node) { matchStack.Add(node); }
    ~ScopedNode() { matchStack.Pop(); }
};
struct ASTBinExpr : ASTExpr { ASTExpr *left,*right; };
struct ASTUnExpr : ASTExpr { ASTExpr *operand; };
struct ASTConstValExpr : ASTExpr { MLGameString value; };
struct ASTFunCall : ASTNode { ASTLValExpr *callee; ASTNodeList<ASTExpr *> arguments; ASTNodeList<ASTExpr *> &GetArguments() { return arguments; } };
struct ASTFunCallExpr : ASTExpr { ASTFunCall *call; };
void Print(ASTExpr *,std::ostream &);
void Print(ASTLValExpr *,std::ostream &);
template <class T> void Print(ASTNodeList<T> &,std::ostream &,const char *);

void Print(ASTFunCall *,std::ostream &);
struct ASTStmt : ASTNode { int kind; };
struct ASTIfStmt : ASTStmt { ASTExpr *condition; ASTStmt *body,*alternate; };
struct ASTDoStmt : ASTStmt { ASTExpr *condition; ASTStmt *body; };
struct ASTForStmt : ASTStmt { ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body; };
struct ASTAssignStmt : ASTStmt { ASTLValExpr *target; ASTExpr *value; };
struct ASTBlockStmt : ASTStmt { ASTNodeList<ASTStmt *> statements; };
struct ASTFunCallStmt : ASTStmt { ASTFunCall *call; };
struct ASTVarDeclStmt : ASTStmt { ASTDecl *declaration; };
struct ASTDecl : ASTNode { int kind; };
struct ASTVarDecl : ASTDecl {};
struct ASTFuncDecl : ASTDecl { MLGameString name; ASTNodeList<ASTVarDecl *> parameters; };
struct ASTFunctionDecl : ASTDecl { ASTFuncDecl *signature; ASTStmt *body; };
struct ASTLValIDExpr : ASTLValExpr {
    MLGameString name;
};
struct ASTLValMemExpr : ASTLValExpr {
    ASTLValExpr *base;
    ASTLValExpr *member;
};
struct ASTLValArrayExpr : ASTLValExpr {
    ASTLValExpr *base;
    ASTExpr *index;
};

void Print(ASTStmt *,std::ostream &); void Print(ASTDecl *,std::ostream &);


template <class T>
void Print(ASTNodeList<T> &list, std::ostream &output, const char *separator)
{
    for (int i = 0; i < list.length; ++i) {
        Print(list[i], output);
        if (i + 1 != list.length)
            output << separator;
    }
}

void Print(ASTFunCall *call,std::ostream &output) {
    Print(call->callee,output);
    output << "(";
    Print(call->arguments,output,", ");
    output << ")";
}

void Print(ASTStmt *node,std::ostream &output)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTIfStmt *stmt=static_cast<ASTIfStmt *>(node);
        output << "if(";
        Print(stmt->condition,output);
        output << ") " << std::endl;
        Print(stmt->body,output);
        if (stmt->alternate) {
            output << " else ";
            Print(stmt->alternate,output);
        }
        break;
    }
    case 1: {
        ScopedNode scope(node);
        ASTDoStmt *stmt=static_cast<ASTDoStmt *>(node);
        output << "while ";
        Print(stmt->condition,output);
        output << " do ";
        Print(stmt->body,output);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTForStmt *stmt=static_cast<ASTForStmt *>(node);
        output << "for(";
        Print(stmt->initial,output);
        output << "; ";
        Print(stmt->condition,output);
        output << "; ";
        Print(stmt->step,output);
        output << ")" << std::endl;
        Print(stmt->body,output);
        break;
    }
    case 3: {
        ScopedNode scope(node);
        ASTAssignStmt *stmt=static_cast<ASTAssignStmt *>(node);
        Print(stmt->target,output);
        output << " = ";
        Print(stmt->value,output);
        output << ";";
        break;
    }
    case 4: {
        ScopedNode scope(node);
        ASTBlockStmt *stmt=static_cast<ASTBlockStmt *>(node);
        output << std::endl << "{" << std::endl;
        Print(stmt->statements,output,"\n");
        output << "}" << std::endl;
        break;
    }
    case 5: {
        ScopedNode scope(node);
        ASTFunCall *call=static_cast<ASTFunCallStmt *>(node)->call; Print(call,output);
        output << ";";
        break;
    }
    case 6: {
        ScopedNode scope(node);
        Print(static_cast<ASTVarDeclStmt *>(node)->declaration,output);
        output << ";";
        break;
    }
    case 7: {
        ScopedNode scope(node);
        output << ";";
        break;
    }
    case 8: {
        ScopedNode scope(node);
        break;
    }
    }
}

void Print(ASTExpr *node,std::ostream &output)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        ASTBinExpr *binary=static_cast<ASTBinExpr *>(node);
        Print(binary->left,output);
        output << " # ";
        Print(binary->right,output);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        output << " #";
        Print(static_cast<ASTUnExpr *>(node)->operand,output);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        output << static_cast<ASTConstValExpr *>(node)->value.c_str();
        break;
    }
    case 3: {
        ScopedNode scope(node);
        Print(static_cast<ASTLValExpr *>(node),output);
        break;
    }
    case 4:
        {
            ScopedNode scope(node);
            ASTFunCall *call=static_cast<ASTFunCallExpr *>(node)->call;
            Print(call,output);
        }
        return;
    }
}

void Print(ASTLValExpr *node, std::ostream &output)
{
    if (!node) return;
    switch (node->lvalueKind) {
    case -1: return;
    case 0: {
        ScopedNode entry(node);
        output << static_cast<ASTLValIDExpr *>(node)->name.c_str();
    }
        return;
    case 1: {
        ScopedNode entry(node);
        ASTLValArrayExpr *array = static_cast<ASTLValArrayExpr *>(node);
        Print(array->base, output);
        output << "[";
        Print(array->index, output);
        output << "]";
    }
        break;
    case 2: {
        ScopedNode entry(node);
        ASTLValMemExpr *member = static_cast<ASTLValMemExpr *>(node);
        Print(member->base, output);
        output << ".";
        Print(member->member, output);
    }
        break;
    }
}

void Print(ASTDecl *node,std::ostream &output)
{
    if (!node) return;
    switch (node->kind) {
    case -1: return;
    case 0: {
        ScopedNode scope(node);
        break;
    }
    case 1: {
        ScopedNode scope(node);
        break;
    }
    case 2: {
        ScopedNode scope(node);
        ASTFuncDecl *decl=static_cast<ASTFuncDecl *>(node);
        output << decl->name.c_str() << "(";
        Print(decl->parameters,output,", ");
        output << ")";
        break;
    }
    case 3:
        {
            ScopedNode scope(node);
            ASTFunctionDecl *decl=static_cast<ASTFunctionDecl *>(node);
            if (decl->body) Print(decl->body,output);
            else output << ';';
        }
        return;
    }
}


struct ASTModule : ASTNode {
    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl *> constants;
    ASTNodeList<ASTDecl *> declarations_;
};
void Printer_UglyPrint(ASTModule *module, std::ostream &output)
{
    Print(module->declarations_, output, "\n");
}
