// Reconstructed import binding from VUC's 0x0804cd30.
#include <fstream>
#include <iostream>
#include <vector>
#include "../src/MLGameString.h"
struct Type {
    unsigned flags, component, width;
    bool isParameter, indirect, property2, property3;
    Type(unsigned k=0):flags(k),component(0),width(0),isParameter(false),
        indirect(false),property2(false),property3(false) { if (flags==4) flags=0x3c04; }
    Type(const Type &t) { *this=t; }
};
struct SymbolTableEntry {
    Type type,returnType;
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
    SymbolTableEntry(const Type &t,const MLGameString &n):
        type(t),returnType(6),name(n),registerName("",false) {}
    SymbolTableEntry(const Type &t,const MLGameString &n,const std::vector<Type> &p):
        type(t),returnType(6),name(n),params(p),registerName("",false) {}
};
struct SymbolTable { void Enter(const MLGameString &,SymbolTableEntry *); };
extern char inputPath[];
extern bool error;
bool TryOpenFile(const char *);
std::istream &operator>>(std::istream &,Type &);
void Bind(MLGameString &name,SymbolTable &symbols)
{
    std::ifstream input;
    MLTempString path("%s%s.vum",inputPath,name.c_str());
    if (TryOpenFile(path.text)) input.open(path.text);
    else {
        MLTempString local("%s.vum",name.c_str());
        if (TryOpenFile(local.text)) input.open(local.text);
        else {
            const char *module=name.c_str();
            error=true;
            std::cout << "Error: Module '" << module << "' does not exist!" << std::endl;
            return;
        }
    }
    char token[1024],reg[1024];
    while (!input.eof()) {
        input >> token;
        if (token[0]=='$') {
            Type type(0);
            input >> type;
            type.isParameter=false;
            input >> reg;
            SymbolTableEntry *entry=new SymbolTableEntry(Type(type),MLGameString(token+1,false));
            entry->registerName=MLGameString(reg,false);
            symbols.Enter(MLGameString(token+1,false),entry);
        } else if (!input.eof()) {
            Type result(0);
            std::vector<Type> params;
            int count;
            input >> result;
            input >> count;
            for (int i=0;i<count;++i) {
                Type type(0);
                input >> type;
                params.push_back(type);
            }
            SymbolTableEntry *entry=new SymbolTableEntry(Type(5),MLGameString(token,false),params);
            entry->returnType=Type(result);
            symbols.Enter(MLGameString(token,false),entry);
        }
    }
}
