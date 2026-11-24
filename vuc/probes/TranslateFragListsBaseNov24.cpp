// VUC fragment-list translation: exact 240-byte variable and declaration
// instantiations using GCC 3.3.3 configured against GNU as 2.15.
struct ASTDecl {};
struct ASTVarDecl : ASTDecl {};
namespace IR { struct Fragment_Data; }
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
TranslateFragList<ASTVarDecl *>(ASTNodeList<ASTVarDecl *> &);
template ASTNodeList<IR::Fragment_Data *>
TranslateFragList<ASTDecl *>(ASTNodeList<ASTDecl *> &);
