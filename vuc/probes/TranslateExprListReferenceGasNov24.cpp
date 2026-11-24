// Original-length expression-list reconstruction (246/256 bytes).
struct ASTExpr {};
namespace IR { struct Expr_Data; }
IR::Expr_Data *Translate(ASTExpr *, unsigned, int);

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
        length = previous;
        capacity = expanded;
    }
    void Add(const T &item)
    {
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = item;
    }
};

ASTNodeList<IR::Expr_Data *> Translate(ASTNodeList<ASTExpr *> &input)
{
    ASTNodeList<IR::Expr_Data *> result;
    for (int i = 0; i < input.length; ++i) {
        ASTExpr *const &expr = input.entries[i];
        result.Add(Translate(expr, 0x3c00, 0));
    }
    return result;
}
