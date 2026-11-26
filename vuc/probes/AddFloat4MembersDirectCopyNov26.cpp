// Original Binder float4 member initialization, reconstructed from the 15 entries.
#include "../src/MLGameString.h"
#include <vector>
struct Type {
    unsigned flags, component, width;
    bool isParameter, indirect, property2, property3;
    Type(const Type &t):flags(t.flags),component(t.component),width(t.width),isParameter(t.isParameter),indirect(t.indirect),property2(t.property2),property3(t.property3) {}
    Type(unsigned kind=6):flags(kind),component(0),width(0),isParameter(false),indirect(false),property2(false),property3(false) {
        if (flags==4) flags=0x3c04;
    }
};
struct SymbolTableEntry {
    Type type, returnType;
    MLGameString name;
    std::vector<Type> params;
    MLGameString registerName;
    SymbolTableEntry(const Type &t,const MLGameString &n)
        : type(t),returnType(),name(n),registerName("",false) {}
};
struct SymbolTable { void Enter(const MLGameString &,SymbolTableEntry *); };
void AddFloat4Members(SymbolTable &table)
{
    { const MLGameString name=MLGameString("x",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x400; table.Enter(MLGameString("x",false),entry); }
    { const MLGameString name=MLGameString("y",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x800; table.Enter(MLGameString("y",false),entry); }
    { const MLGameString name=MLGameString("z",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x1000; table.Enter(MLGameString("z",false),entry); }
    { const MLGameString name=MLGameString("w",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(3),name); entry->type.width=0x2000; table.Enter(MLGameString("w",false),entry); }
    { const MLGameString name=MLGameString("xy",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0xc04),name); table.Enter(MLGameString("xy",false),entry); }
    { const MLGameString name=MLGameString("xz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1404),name); table.Enter(MLGameString("xz",false),entry); }
    { const MLGameString name=MLGameString("xw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2404),name); table.Enter(MLGameString("xw",false),entry); }
    { const MLGameString name=MLGameString("yz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1804),name); table.Enter(MLGameString("yz",false),entry); }
    { const MLGameString name=MLGameString("yw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2804),name); table.Enter(MLGameString("yw",false),entry); }
    { const MLGameString name=MLGameString("zw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3004),name); table.Enter(MLGameString("zw",false),entry); }
    { const MLGameString name=MLGameString("xyz",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x1c04),name); table.Enter(MLGameString("xyz",false),entry); }
    { const MLGameString name=MLGameString("xyw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x2c04),name); table.Enter(MLGameString("xyw",false),entry); }
    { const MLGameString name=MLGameString("xzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3404),name); table.Enter(MLGameString("xzw",false),entry); }
    { const MLGameString name=MLGameString("yzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3804),name); table.Enter(MLGameString("yzw",false),entry); }
    { const MLGameString name=MLGameString("xyzw",false); SymbolTableEntry *entry=new SymbolTableEntry(Type(0x3c04),name); table.Enter(MLGameString("xyzw",false),entry); }
}
