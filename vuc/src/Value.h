#ifndef VUC_VALUE_H
#define VUC_VALUE_H
#include "Type.h"
#include "MLGameString.h"
struct ASTExpr;
struct ASTConstValExpr;
enum TypeID { ValueTypeError = ASTTypeError, ValueInteger = ASTTypeInt };

struct ASTLValExpr;

// Recovered historical API. Native invalid operations return a zeroed
// ASTTypeError value. The class is not used by the current CLI pipeline.
struct Value {
    Type type;
    union {
        int bits;
        float values[4];
    };
    Value();
    void Set(const ASTExpr *expr);
    void Set(const ASTConstValExpr *expression);
    void Set(const ASTLValExpr *);
    Value operator+(const Value &other) const;
    Value operator-(const Value &other) const;
    Value operator*(const Value &other) const;
    Value operator/(const Value &other) const;
    Value operator==(const Value &other) const;
    Value operator!=(const Value &other) const;
    Value operator>(const Value &other) const;
    Value operator<(const Value &other) const;
    Value operator>=(const Value &other) const;
    Value operator<=(const Value &other) const;
    Value operator&&(const Value &other) const;
    Value operator||(const Value &other) const;
    Value operator&(const Value &other) const;
    Value operator|(const Value &other) const;
    MLGameString ToString() const;
    static bool TypeConvert(const Value &first, const Value &second, Value &left, Value &right);
    static bool TypeConvertForce(const TypeID desired, const Value &first,
                                 const Value &second, Value &left, Value &right);
};

#endif
