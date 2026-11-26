// Authenticated original-length partial (0x0806ab10), not an exact body.
// The ABI view and list growth remain provisional.
#include <vector>
// Translation using the recovered VUC ASTNodeList growth and copy semantics.
#include <cstring>
struct Type {
    unsigned kind,component,width;
    bool isParameter,indirect,property2,property3;
};
struct TypeVector {
    Type *begin,*end,*capacity;
    Type &operator[](int i) { return begin[i]; }
};
struct FunctionSignature {
    unsigned result[4],flags,reserved[3];
    void *name;
    std::vector<Type> parameters;
};
struct ASTLValExpr {
    unsigned reserved[8];
    FunctionSignature *signature;
};
struct ASTExpr;
struct ASTFunCall {
    unsigned reserved[2];
    ASTLValExpr *callee;
    int argumentCount,argumentCapacity;
    ASTExpr **arguments;
};
template <class T> struct ASTNodeList {
    int length,capacity;
    T *entries;
    ASTNodeList() : length(0), capacity(0), entries(0) {}
    inline __attribute__((always_inline)) void Resize(int expanded) {
        int previous=length;
        T *old=entries;
        entries=new T[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(T));
        capacity=expanded;
        length=previous;
    }
    inline __attribute__((always_inline)) void Add(const T &item) {
        if (length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=item;
    }
    ASTNodeList(const ASTNodeList &other) __attribute__((always_inline));
};
template<class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList &other) : length(0),capacity(0),entries(0) {
        if (other.capacity) {
            entries=new T[other.capacity];
            if (other.entries) __builtin_memcpy(entries,other.entries,other.length*sizeof(T));
            capacity=other.capacity;
            length=other.length;
        }
    }
namespace IR {
struct FunCallInfo {
    bool vectorReturn;
    ASTNodeList<bool> format;
    ASTNodeList<unsigned int> flags;
    FunCallInfo(bool result,const ASTNodeList<bool> &f,const ASTNodeList<unsigned int> &p)
        : vectorReturn(result),format(f),flags(p) {}
};
}
IR::FunCallInfo TranslateCallInfo(ASTFunCall *call)
{
    ASTNodeList<bool> format;
    ASTNodeList<unsigned int> flags;
    std::vector<Type> &types=call->callee->signature->parameters;
    for (int i=0;i<call->argumentCount;++i) {
        format.Add(types[i].indirect);
        unsigned mask=1;
        if(types[i].kind!=3){mask=0;if((types[i].kind&4)&&!(types[i].kind&256))mask=15;}
        flags.Add(mask);
    }
    return IR::FunCallInfo((call->callee->signature->flags&6)!=6,format,flags);
}
