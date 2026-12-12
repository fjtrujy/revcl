#include "AST.h"
// Exact statement printer (0x0805b7e0), with genuine lvalue and call printer predecessors.
#include "MLGameString.h"
#include <iostream>
#include "ASTNodeList.h"

struct ASTDecl; struct ASTStmt;
struct SymbolTableEntry;
#include "ASTNode.h"

// Original diagnostic stack layout; storage growth retains its previous size.
#include "MatchStack.h"

void Print(ASTExpr *,std::ostream &);
void Print(ASTLValExpr *,std::ostream &);
template <class T> void Print(ASTNodeList<T> &,std::ostream &,const char *);

void Print(ASTFunCall *,std::ostream &);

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
    Print(call->args,output,", ");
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
        if (stmt->otherwise) {
            output << " else ";
            Print(stmt->otherwise,output);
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
        Print(stmt->left,output);
        output << " = ";
        Print(stmt->right,output);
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
        Print(static_cast<ASTVarDeclStmt *>(node)->decl,output);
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
    switch (node->lvalKind) {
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

void Printer_UglyPrint(ASTModule *module, std::ostream &output)
{
    Print(module->functions, output, "\n");
}
