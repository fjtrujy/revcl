#include <iostream>
// Historical match-only function-call assembler; original 0x080541b0.
#include "MLGameString.h"
#include <cstring>

template<class T> struct ASTNodeList {
    int length,capacity; T *entries;
    T &operator[](int i){return entries[i];}
    const T &operator[](int i)const{return entries[i];}
    int Size() const {return length;}
    void Resize(int expanded){Resize(expanded,entries,length);}
    void Resize(int expanded,T *old,int n){entries=reinterpret_cast<T*>(new char[expanded*sizeof(T)]);if(old)__builtin_memcpy(entries,old,n*sizeof(T));capacity=expanded;length=n;}
    void Add(const T &item){if(length>=capacity)Resize(capacity?2*capacity:16);entries[length++]=item;}
    ASTNodeList &operator+=(const ASTNodeList &o){for(int i=0;i<o.length;++i) Add(o.entries[i]);return *this;}
    ASTNodeList &operator=(const ASTNodeList &o){if(o.capacity){int n=o.length;T *old=o.entries;entries=reinterpret_cast<T*>(new char[o.capacity*sizeof(T)]);if(old)__builtin_memcpy(entries,old,n*sizeof(T));capacity=o.capacity;length=n;}return *this;}
    ASTNodeList():length(0),capacity(0),entries(0){}
    ASTNodeList(const ASTNodeList &other) __attribute__((always_inline));
};
template<class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList<T> &other):length(0),capacity(0),entries(0) {
        int cap=other.capacity;
        if (cap) {
            int n=other.length;
            T *old=other.entries;
            entries=reinterpret_cast<T*>(new char[cap*sizeof(T)]);
            if (old) __builtin_memcpy(entries,old,n*sizeof(T));
            capacity=cap;
            length=n;
        }
    }
namespace IR {
struct Expr_Data;
struct Register {
    MLGameString name;
    unsigned channels;
    Register(const MLGameString &n,unsigned c):name(n),channels(c) {}
};
struct FunCallInfo {
    bool registerReturn;
    ASTNodeList<bool> format;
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
        if (info.format[i]) {
            IR::Expr_Data *&argument=arguments[i];
            IR::Register assembled=Assemble(IR::Register(InstructionList::GenTmp("tmp"),0),argument,instructions);
            registers.Add(assembled);
        } else {
            IR::Expr_Data *&argument=arguments[i];
            unsigned mask=info.parameterFlags[i];
            IR::Register assembled=AssembleExprReg(IR::Register(InstructionList::GenTmp("tmp"),mask),argument,instructions,15);
            registers.Add(assembled);
        }
    }
    MLTempString call("%s%s",function.c_str()," ");
    if (info.registerReturn) {
        call+=MLTempString(target.name.c_str());
        call+=MLTempString(" ");
    }
    for (int i=0; i<registers.length; ++i)
        call+=MLTempString(registers[i].name.c_str())+MLTempString(" ");
    instructions.Add(call.text);
    return target;
}
