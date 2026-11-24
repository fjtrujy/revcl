// Experimental function-call assembly, reconstructed from original 0x080541b0.
#include "../src/MLGameString.h"
#include <cstring>

template<class T> struct ASTNodeList {
    int length, capacity;
    T *entries;
    ASTNodeList():length(0),capacity(0),entries(0) {}
    void Add(const T &element) {
        int oldSize=length;
        if (oldSize>=capacity) {
            int newCapacity=capacity ? capacity*2 : 16;
            T *oldEntries=entries;
            // Historical lists allocate raw storage, copy the old elements,
            // without releasing the old storage in this function.
            entries=reinterpret_cast<T *>(new char[newCapacity*sizeof(T)]);
            if (oldEntries)
                __builtin_memcpy(entries,oldEntries,oldSize*sizeof(T));
            length=oldSize;
            capacity=newCapacity;
        }
        entries[oldSize]=element;
        ++length;
    }
};
namespace IR {
struct Expr_Data;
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
}
class InstructionList {
public:
    static MLGameString GenTmp(const char *);
    void Add(const char *,...);
};
IR::Register Assemble(const IR::Register &,IR::Expr_Data *,InstructionList &);
IR::Register AssembleExprReg(const IR::Register &,IR::Expr_Data *,InstructionList &,int);

IR::Register AssembleFunCall(const IR::FunCallInfo &info,const IR::Register &target,
    const MLGameString &function,ASTNodeList<IR::Expr_Data *> &arguments,
    InstructionList &instructions)
{
    ASTNodeList<IR::Register> registers;
    for (int i=0; i<arguments.length; ++i) {
        if (info.format.entries[i]) {
            IR::Register reg(InstructionList::GenTmp("tmp"),0);
            registers.Add(Assemble(reg,arguments.entries[i],instructions));
        } else {
            IR::Register reg(InstructionList::GenTmp("tmp"),info.parameterFlags.entries[i]);
            registers.Add(AssembleExprReg(reg,arguments.entries[i],instructions,15));
        }
    }
    MLTempString call("%s%s",function.c_str()," ");
    if (info.registerReturn) {
        call+=MLTempString(target.name.c_str());
        call+=MLTempString(" ");
    }
    for (int i=0; i<registers.length; ++i)
        call+=MLTempString(registers.entries[i].name.c_str())+MLTempString(" ");
    instructions.Add(call.text);
    return target;
}
