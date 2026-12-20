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
    case ASTStmt::Invalid: return;
    case ASTStmt::IfStmt: {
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
    case ASTStmt::DoStmt: {
        ScopedNode scope(node);
        ASTDoStmt *stmt=static_cast<ASTDoStmt *>(node);
        output << "while ";
        Print(stmt->condition,output);
        output << " do ";
        Print(stmt->body,output);
        break;
    }
    case ASTStmt::For: {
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
    case ASTStmt::Assign: {
        ScopedNode scope(node);
        ASTAssignStmt *stmt=static_cast<ASTAssignStmt *>(node);
        Print(stmt->left,output);
        output << " = ";
        Print(stmt->right,output);
        output << ";";
        break;
    }
    case ASTStmt::Block: {
        ScopedNode scope(node);
        ASTBlockStmt *stmt=static_cast<ASTBlockStmt *>(node);
        output << std::endl << "{" << std::endl;
        Print(stmt->statements,output,"\n");
        output << "}" << std::endl;
        break;
    }
    case ASTStmt::Call: {
        ScopedNode scope(node);
        ASTFunCall *call=static_cast<ASTFunCallStmt *>(node)->call; Print(call,output);
        output << ";";
        break;
    }
    case ASTStmt::Declaration: {
        ScopedNode scope(node);
        Print(static_cast<ASTVarDeclStmt *>(node)->decl,output);
        output << ";";
        break;
    }
    case ASTStmt::Return: {
        ScopedNode scope(node);
        output << ";";
        break;
    }
    case ASTStmt::Break: {
        ScopedNode scope(node);
        break;
    }
    }
}

void Print(ASTExpr *node,std::ostream &output)
{
    if (!node) return;
    switch (node->kind) {
    case ASTExpr::Invalid: return;
    case ASTExpr::Binary: {
        ScopedNode scope(node);
        ASTBinExpr *binary=static_cast<ASTBinExpr *>(node);
        Print(binary->left,output);
        output << " # ";
        Print(binary->right,output);
        break;
    }
    case ASTExpr::Unary: {
        ScopedNode scope(node);
        output << " #";
        Print(static_cast<ASTUnExpr *>(node)->operand,output);
        break;
    }
    case ASTExpr::Constant: {
        ScopedNode scope(node);
        output << static_cast<ASTConstValExpr *>(node)->value.c_str();
        break;
    }
    case ASTExpr::LValue: {
        ScopedNode scope(node);
        Print(static_cast<ASTLValExpr *>(node),output);
        break;
    }
    case ASTExpr::Call:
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
    case ASTLValExpr::InvalidLValue: return;
    case ASTLValExpr::Identifier: {
        ScopedNode entry(node);
        output << static_cast<ASTLValIDExpr *>(node)->name.c_str();
    }
        return;
    case ASTLValExpr::Array: {
        ScopedNode entry(node);
        ASTLValArrayExpr *array = static_cast<ASTLValArrayExpr *>(node);
        Print(array->base, output);
        output << "[";
        Print(array->index, output);
        output << "]";
    }
        break;
    case ASTLValExpr::Member: {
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
    case ASTDecl::Invalid: return;
    case ASTDecl::Variable: {
        ScopedNode scope(node);
        break;
    }
    case ASTDecl::ArrayVariable: {
        ScopedNode scope(node);
        break;
    }
    case ASTDecl::FunctionSignature: {
        ScopedNode scope(node);
        ASTFuncDecl *decl=static_cast<ASTFuncDecl *>(node);
        output << decl->name.c_str() << "(";
        Print(decl->parameters,output,", ");
        output << ")";
        break;
    }
    case ASTDecl::Function:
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
