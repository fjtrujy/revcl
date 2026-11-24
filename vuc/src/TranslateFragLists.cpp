#include "MLGameString.h"
namespace IR {
class Fragment_Data {
public:
    virtual void zzzzMakeRTTIWork();
    int kind;
    Fragment_Data(int type) : kind(type) {}
};
class FragImport_Data : public Fragment_Data {
public:
    MLGameString name;
    explicit FragImport_Data(const MLGameString &text)
        : Fragment_Data(0), name(text) {}
};
}
static inline IR::Fragment_Data *TranslateFrag(const MLGameString &name)
{
    return new IR::FragImport_Data(name);
}

// Exact import, variable and declaration fragment-list instantiations.
// GCC 3.3.3 configured against GNU as 2.15.
struct ASTExpr {};
struct ASTDecl {};
struct ASTVarDecl : ASTDecl {};
IR::Fragment_Data *TranslateFrag(ASTDecl *);

template <class T> struct ASTNodeList {
    int length, capacity;
    T *entries;

    ASTNodeList() : length(0), capacity(0), entries(0) {}
    void Resize(int expanded)
    {
        int previous = length;
        T *old = entries;
        entries = new T[expanded];
        if (old)
            __builtin_memcpy(entries, old, previous * sizeof(T));
        capacity = expanded;
        length = previous;
    }
    void Add(const T &item)
    {
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = item;
    }
};

template <class T>
ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &input)
{
    ASTNodeList<IR::Fragment_Data *> result;
    for (int i = 0; i < input.length; ++i)
        result.Add(TranslateFrag(input.entries[i]));
    return result;
}

template ASTNodeList<IR::Fragment_Data *>
TranslateFragList<MLGameString>(ASTNodeList<MLGameString> &);
template ASTNodeList<IR::Fragment_Data *>
TranslateFragList<ASTVarDecl *>(ASTNodeList<ASTVarDecl *> &);
template ASTNodeList<IR::Fragment_Data *>
TranslateFragList<ASTDecl *>(ASTNodeList<ASTDecl *> &);
