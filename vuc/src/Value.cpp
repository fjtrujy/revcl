#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "MLGameString.h"

extern "C" long __strtol_internal(const char *, char **, int, int);
extern "C" double __strtod_internal(const char *, char **, int);

enum TypeID { ValueUnknown = 0, ValueInteger = 1 };

struct Type {
    Type() : kind(0), component(0), width(0), isParameter(0), isConstant(0), unsizedArray(0), isUnsigned(0) {}
    int kind;
    unsigned component, width;
    unsigned char isParameter, isConstant, unsizedArray, isUnsigned;
};

struct ASTNode { virtual void apa(); int line; };
struct ASTExpr : ASTNode { unsigned kind; };

struct ASTLValExpr;

struct ASTConstValExpr : ASTExpr {
    Type type;
    MLGameString source;
};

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

Value::Value() {}

void Value::Set(const ASTExpr *expr)
{
    if (expr->kind == 2)
        Set((const ASTConstValExpr *)expr);
    else if (expr->kind == 3)
        Set((const ASTLValExpr *)expr);
}

void Value::Set(const ASTConstValExpr *expression)
{
    type = expression->type;
    switch (type.kind) {
    case 1:
        bits = __strtol_internal(expression->source.c_str(), 0, 10, 0);
        break;
    case 2: {
        const char *first = expression->source.c_str();
        if (std::strcmp(first, "true") == 0) bits = 1;
        else if (std::strcmp(expression->source.c_str(), "false") == 0) bits = 0;
        else bits = __strtol_internal(expression->source.c_str(), 0, 10, 0);
        break;
    }
    case 3:
        values[0] = (float)__strtod_internal(expression->source.c_str(), 0, 0);
        break;
    case 4: {
        const char *text = expression->source.c_str();
        char scratch[64];
        for (int i = 0; i < 3; ++i) {
            int length = std::strrchr(text, ',') - text;
            std::memcpy(scratch, text, length);
            scratch[length] = 0;
            values[i] = (float)__strtod_internal(scratch, 0, 0);
            text += length + 1;
        }
        values[3] = (float)__strtod_internal(text, 0, 0);
        break;
    }
    }
}

void Value::Set(const ASTLValExpr *) {}

Value Value::operator+(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: result.bits += temporary.bits; break;
        case 3: result.values[0] += temporary.values[0]; break;
        case 4:
            result.values[0] += temporary.values[0];
            result.values[1] += temporary.values[1];
            result.values[2] += temporary.values[2];
            result.values[3] += temporary.values[3];
            break;
        }
    }
    return result;
}

Value Value::operator-(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: result.bits -= temporary.bits; break;
        case 3: result.values[0] -= temporary.values[0]; break;
        case 4:
            result.values[0] -= temporary.values[0];
            result.values[1] -= temporary.values[1];
            result.values[2] -= temporary.values[2];
            result.values[3] -= temporary.values[3];
            break;
        }
    }
    return result;
}

Value Value::operator*(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: result.bits *= temporary.bits; break;
        case 3: result.values[0] *= temporary.values[0]; break;
        case 4:
            result.values[0] *= temporary.values[0];
            result.values[1] *= temporary.values[1];
            result.values[2] *= temporary.values[2];
            result.values[3] *= temporary.values[3];
            break;
        }
    }
    return result;
}

Value Value::operator/(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: result.bits = (int)result.bits / (int)temporary.bits; break;
        case 3: { float divisor = temporary.values[0]; result.values[0] /= divisor; break; }
        case 4:
            result.values[0] *= 1.0f / temporary.values[0];
            result.values[1] *= 1.0f / temporary.values[1];
            result.values[2] *= 1.0f / temporary.values[2];
            result.values[3] *= 1.0f / temporary.values[3];
            break;
        }
    }
    return result;
}

Value Value::operator==(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits == temporary.bits); break;
        case 3: result.bits = (result.values[0] == temporary.values[0]); break;
        case 4:
            result.bits = (result.values[0] == temporary.values[0] &&
                           result.values[1] == temporary.values[1] &&
                           result.values[2] == temporary.values[2] &&
                           result.values[3] == temporary.values[3]);
            break;
        }
    }
    return result;
}

Value Value::operator!=(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits != temporary.bits); break;
        case 3: result.bits = (result.values[0] != temporary.values[0]); break;
        case 4:
            result.bits = (result.values[0] != temporary.values[0] &&
                           result.values[1] != temporary.values[1] &&
                           result.values[2] != temporary.values[2] &&
                           result.values[3] != temporary.values[3]);
            break;
        }
    }
    return result;
}

Value Value::operator>(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits > temporary.bits); break;
        case 3: result.bits = (result.values[0] > temporary.values[0]); break;
        case 4:
            result.bits = (result.values[0] > temporary.values[0] &&
                           result.values[1] > temporary.values[1] &&
                           result.values[2] > temporary.values[2] &&
                           result.values[3] > temporary.values[3]);
            break;
        }
    }
    return result;
}

Value Value::operator<(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits < temporary.bits); break;
        case 3: result.bits = (result.values[0] < temporary.values[0]); break;
        case 4:
            result.bits = (result.values[0] < temporary.values[0] &&
                           result.values[1] < temporary.values[1] &&
                           result.values[2] < temporary.values[2] &&
                           result.values[3] < temporary.values[3]);
            break;
        }
    }
    return result;
}

Value Value::operator>=(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits >= temporary.bits); break;
        case 3: result.bits = (result.values[0] >= temporary.values[0]); break;
        case 4:
            result.bits = (result.values[0] >= temporary.values[0] &&
                           result.values[1] >= temporary.values[1] &&
                           result.values[2] >= temporary.values[2] &&
                           result.values[3] >= temporary.values[3]);
            break;
        }
    }
    return result;
}

Value Value::operator<=(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits <= temporary.bits); break;
        case 3: result.bits = (result.values[0] <= temporary.values[0]); break;
        case 4:
            result.bits = (result.values[0] <= temporary.values[0] &&
                           result.values[1] <= temporary.values[1] &&
                           result.values[2] <= temporary.values[2] &&
                           result.values[3] <= temporary.values[3]);
            break;
        }
    }
    return result;
}

Value Value::operator&&(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits && temporary.bits); break;
        case 3: result.bits = (result.values[0] && temporary.values[0]); break;
        case 4:
            result.bits = ((result.values[0] && temporary.values[0]) &&
                           (result.values[1] && temporary.values[1]) &&
                           (result.values[2] && temporary.values[2]) &&
                           (result.values[3] && temporary.values[3]));
            break;
        }
    }
    return result;
}

Value Value::operator||(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 2;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (result.type.kind) {
        case 1: case 2: result.bits = (result.bits || temporary.bits); break;
        case 3: result.bits = (result.values[0] != 0.0f || temporary.values[0] != 0.0f); break;
        case 4:
            result.bits = ((result.values[0] != 0.0f || temporary.values[0] != 0.0f)) &&
                          ((result.values[1] != 0.0f || temporary.values[1] != 0.0f)) &&
                          ((result.values[2] != 0.0f || temporary.values[2] != 0.0f)) &&
                          ((result.values[3] != 0.0f || temporary.values[3] != 0.0f));
            break;
        }
    }
    return result;
}

Value Value::operator&(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 1;
    if (TypeConvertForce(ValueInteger, *this, other, result, temporary))
        result.bits &= temporary.bits;
    return result;
}

Value Value::operator|(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.kind = 1;
    if (TypeConvertForce(ValueInteger, *this, other, result, temporary))
        result.bits |= temporary.bits;
    return result;
}

MLGameString Value::ToString() const
{
    char buffer[64] = "";
    switch (type.kind) {
    case 1:
    case 2:
        std::sprintf(buffer, "%d", bits);
        break;
    case 3:
        std::sprintf(buffer, "%f", values[0]);
        break;
    case 4:
        std::sprintf(buffer, "%f,%f,%f,%f",
                     values[0], values[1], values[2], values[3]);
        break;
    }
    return MLGameString(buffer, false);
}

bool Value::TypeConvert(const Value &first, const Value &second,
                        Value &left, Value &right)
{
    left = first;
    right = second;
    if (first.type.kind == second.type.kind)
        return true;

    switch (left.type.kind) {
    case 1: case 2:
        switch (right.type.kind) {
        case 1: case 2:
            right.type.kind = 1;
            return true;
        case 3:
            left.values[0] = (float)left.bits;
            left.type.kind = 3;
            return true;
        }
        break;
    case 3:
        switch (right.type.kind) {
        case 1: case 2:
            right.values[0] = (float)right.bits;
            right.type.kind = 3;
            return true;
        }
        break;
    }
    return false;
}

bool Value::TypeConvertForce(const TypeID desired, const Value &first,
                             const Value &second, Value &left, Value &right)
{
    left = first;
    right = second;
    if (first.type.kind == desired && second.type.kind == desired)
        return true;
    if (desired == ValueInteger) {
        switch (left.type.kind) {
        case 2: left.type.kind = 2; break;
        case 3: left.type.kind = 3; left.bits = (int)left.values[0]; break;
        default: goto failure;
        }
        switch (right.type.kind) {
        case 2: right.type.kind = 2; break;
        case 3: right.type.kind = 3; right.bits = (int)right.values[0]; break;
        default: goto failure;
        }
        return true;
    }
failure:
    return false;
}
