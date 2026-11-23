// New experimental reconstruction of VUC AST binary operator lowering.
// Original 14-way switch; ordinary GCC 3.3 C++ vtable and allocation idioms.
// These class names and case types are corroborated by the original ELF.
struct Type { unsigned flags, component, width, properties; };
namespace IR {
struct Data { virtual void zzzzMakeRTTIWork(); unsigned kind; };
struct Expr_Data : Data {};
struct Operator_Data : Data {
    explicit Operator_Data(unsigned tag) { kind = tag; }
};
struct Add_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Add_Data(Expr_Data *p) : Operator_Data(13), operand(p) {}
};
struct Sub_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Sub_Data(Expr_Data *p) : Operator_Data(12), operand(p) {}
};
struct Mul_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Mul_Data(Expr_Data *p) : Operator_Data(11), operand(p) {}
};
struct Div_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Div_Data(Expr_Data *p) : Operator_Data(10), operand(p) {}
};
struct Eq_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Eq_Data(Expr_Data *p) : Operator_Data(7), operand(p) {}
};
struct NEq_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit NEq_Data(Expr_Data *p) : Operator_Data(6), operand(p) {}
};
struct Gt_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Gt_Data(Expr_Data *p) : Operator_Data(5), operand(p) {}
};
struct Lt_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Lt_Data(Expr_Data *p) : Operator_Data(4), operand(p) {}
};
struct Gte_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Gte_Data(Expr_Data *p) : Operator_Data(3), operand(p) {}
};
struct Lte_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Expr_Data *operand;
    explicit Lte_Data(Expr_Data *p) : Operator_Data(2), operand(p) {}
};
struct And_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    And_Data() : Operator_Data(1) {}
};
struct Or_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    Or_Data() : Operator_Data(0) {}
};
struct BitwiseAnd_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    BitwiseAnd_Data() : Operator_Data(9) {}
};
struct BitwiseOr_Data : Operator_Data {
    virtual void zzzzMakeRTTIWork();
    BitwiseOr_Data() : Operator_Data(8) {}
};
}
struct ASTBinExpr { enum Operator {
    Add = 0,
    Sub = 1,
    Mul = 2,
    Div = 3,
    Eq = 4,
    NEq = 5,
    Gt = 6,
    Lt = 7,
    Gte = 8,
    Lte = 9,
    And = 10,
    Or = 11,
    BitwiseAnd = 12,
    BitwiseOr = 13
}; };
IR::Expr_Data *Translate(const Type &, unsigned int, int);
IR::Operator_Data *Translate(ASTBinExpr::Operator op, Type type,
                             unsigned int channels, unsigned int allocation)
{
    switch (op) {
    case ASTBinExpr::Add: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Add_Data(operand);
    }
    case ASTBinExpr::Sub: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Sub_Data(operand);
    }
    case ASTBinExpr::Mul: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Mul_Data(operand);
    }
    case ASTBinExpr::Div: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Div_Data(operand);
    }
    case ASTBinExpr::Eq: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Eq_Data(operand);
    }
    case ASTBinExpr::NEq: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::NEq_Data(operand);
    }
    case ASTBinExpr::Gt: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Gt_Data(operand);
    }
    case ASTBinExpr::Lt: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Lt_Data(operand);
    }
    case ASTBinExpr::Gte: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Gte_Data(operand);
    }
    case ASTBinExpr::Lte: {
        IR::Expr_Data *operand = Translate(type, channels, allocation);
        return new IR::Lte_Data(operand);
    }
    case ASTBinExpr::And: return new IR::And_Data();
    case ASTBinExpr::Or: return new IR::Or_Data();
    case ASTBinExpr::BitwiseAnd: return new IR::BitwiseAnd_Data();
    case ASTBinExpr::BitwiseOr: return new IR::BitwiseOr_Data();
    }
    return 0;
}
