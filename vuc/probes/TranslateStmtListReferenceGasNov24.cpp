// Provisional original-length statement-list translation: 116/119.
struct ASTStmt;
template <class T> struct ASTNodeList {
    int length, capacity;
    T *entries;
    T &operator[](int i) { return entries[i]; }
};
namespace IR {
struct Stmt_Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    Stmt_Data(int k) : kind(k) {}
};
struct Seq_Data : Stmt_Data {
    Stmt_Data *first, *second;
    Seq_Data(Stmt_Data *const &a, Stmt_Data *const &b)
        : Stmt_Data(1), first(a), second(b) {}
};
}
IR::Stmt_Data *Translate(ASTStmt *);
IR::Stmt_Data *Translate(ASTNodeList<ASTStmt *> &statements)
{
    IR::Stmt_Data *result = 0;
    for (int i = 0; i < statements.length; ++i) {
        IR::Stmt_Data *item = Translate(statements.entries[i]);
        if (item) {
            if (result)
                result = new IR::Seq_Data(result, item);
            else
                result = item;
        }
    }
    return result;
}
