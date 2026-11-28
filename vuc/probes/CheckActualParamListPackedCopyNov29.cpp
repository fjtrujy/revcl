// Provisional semantic parameter checker recovered from 0x08061a20.
#include <iostream>
#include <vector>
#include "../src/MLGameString.h"
struct Type {
    unsigned flags,component,width;
    union { unsigned packed; struct { bool isParameter,indirect,property2,property3; }; };
    Type() {}
    Type(const Type &t):flags(t.flags),component(t.component),width(t.width),packed(t.packed) {}
};
struct ASTNode { virtual void typeInfo(); int line; };
struct ASTExpr:ASTNode {};
template<class T> struct ASTNodeList {
    int length,capacity;
    T *entries;
    int Size() const {return length;}
 T GetLast() const {int i=length; --i; return entries[i];}
    const T &operator[](int i) const {return entries[i];}
};
extern ASTNodeList<ASTNode*> matchStack;
extern bool error;
extern char *currFileName;
extern const char *typeNames[];
Type Check(ASTExpr *);
static inline const char *ChannelSuffix(const Type &type)
{
    unsigned mask=type.flags&0x3c00;
    if(mask==0x3c00) return "";
    MLTempString suffix(mask?".":"");
    suffix+=MLTempString(type.flags&0x400?"x":"");
    suffix+=MLTempString(type.flags&0x800?"y":"");
    suffix+=MLTempString(type.flags&0x1000?"z":"");
    suffix+=MLTempString(type.flags&0x2000?"w":"");
    return suffix.text;
}
static inline __attribute__((always_inline)) std::ostream &operator<<(std::ostream &out,Type type)
{
    unsigned base=type.flags&~0x3d00u;
    if(type.flags&0x100) {
        const char *suffix=ChannelSuffix(type);
        out << (type.indirect?"const ":"") << typeNames[base] << "[" << (int)type.component << "]" << suffix;
        return out;
    }
    const char *suffix=ChannelSuffix(type);
    out << (type.indirect?"const ":"") << typeNames[base] << suffix;
    return out;
}
static inline std::ostream &ErrorPrefix()
{
    error=true;
    std::cout << currFileName;
    return std::cout << "(" << matchStack.GetLast()->line;
}
template<class T> inline T Min(T a,T b) {return a>b?b:a;}
void CheckActualParamList(const ASTNodeList<ASTExpr*> &args,const std::vector<Type> &params,const MLGameString &name)
{
    if(args.Size()>(int)params.size())
        ErrorPrefix() << "): Too many actual parameters(" << args.Size() << ") to function " << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    else if(args.Size()<(int)params.size())
        ErrorPrefix() << "): Too few actual parameters(" << args.Size() << ") to function " << name.c_str() << " wants (" << params.size() << ")" << std::endl;
    for(int i=0;i<Min((int)params.size(),args.Size());++i) {
        const Type &actual=Check(args[i]);
        const Type &expected=params[i];
        if(actual.flags!=expected.flags)
            ErrorPrefix() << "): type '" << actual << "' must be equal to '" << expected << "'" << std::endl;
    }
}
