// Original statement printer reconstruction, VUC 0x0805b7e0.
#include <ostream>
struct ASTNode { virtual void apa(); int line; };
struct ASTStmt : ASTNode { int kind; };
struct ASTExpr;
struct ASTDecl;
struct ASTLValExpr;
template <class T> struct ASTNodeList { int length,capacity; T *entries; };
struct ASTIfStmt : ASTStmt { ASTExpr *condition; ASTStmt *body,*alternate; };
struct ASTDoStmt : ASTStmt { ASTExpr *condition; ASTStmt *body; };
struct ASTForStmt : ASTStmt { ASTDecl *initial; ASTExpr *condition; ASTStmt *step,*body; };
struct ASTAssignStmt : ASTStmt { ASTLValExpr *target; ASTExpr *value; };
struct ASTBlockStmt : ASTStmt { ASTNodeList<ASTStmt *> statements; };
struct ASTFunCall : ASTNode { ASTLValExpr *callee; ASTNodeList<ASTExpr *> arguments; };
struct ASTFunCallStmt : ASTStmt { ASTFunCall *call; };
struct ASTVarDeclStmt : ASTStmt { ASTDecl *declaration; };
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
void Print(ASTExpr *,std::ostream &);
void Print(ASTLValExpr *,std::ostream &);
void Print(ASTDecl *,std::ostream &);
template <class T> void Print(ASTNodeList<T> &,std::ostream &,const char *);
void Print(ASTFunCall *call,std::ostream &output)
{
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
        Print(static_cast<ASTFunCallStmt *>(node)->call,output);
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
    case 8:
        {
            ScopedNode scope(node);
        }
        return;
    }
}
