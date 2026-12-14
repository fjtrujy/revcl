#include "AST.h"
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "MLGameString.h"

extern "C" long __strtol_internal(const char *, char **, int, int);
extern "C" double __strtod_internal(const char *, char **, int);

enum TypeID { ValueTypeError = ASTTypeError, ValueInteger = ASTTypeInt };

#include "Type.h"


#include "ASTNode.h"


struct ASTLValExpr;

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

Value::Value() : type(0, false) {}

void Value::Set(const ASTExpr *expr)
{
    if (expr->kind == ASTExpr::Constant)
        Set((const ASTConstValExpr *)expr);
    else if (expr->kind == ASTExpr::LValue)
        Set((const ASTLValExpr *)expr);
}

void Value::Set(const ASTConstValExpr *expression)
{
    type = expression->type;
    switch (static_cast<int>(type.flags)) {
    case ASTTypeInt:
        bits = __strtol_internal(expression->value.c_str(), 0, 10, 0);
        break;
    case ASTTypeBool: {
        const char *first = expression->value.c_str();
        if (std::strcmp(first, "true") == 0) bits = 1;
        else if (std::strcmp(expression->value.c_str(), "false") == 0) bits = 0;
        else bits = __strtol_internal(expression->value.c_str(), 0, 10, 0);
        break;
    }
    case ASTTypeFloat:
        values[0] = (float)__strtod_internal(expression->value.c_str(), 0, 0);
        break;
    case ASTTypeFloat4: {
        const char *text = expression->value.c_str();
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
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: result.bits += temporary.bits; break;
        case ASTTypeFloat: result.values[0] += temporary.values[0]; break;
        case ASTTypeFloat4:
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
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: result.bits -= temporary.bits; break;
        case ASTTypeFloat: result.values[0] -= temporary.values[0]; break;
        case ASTTypeFloat4:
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
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: result.bits *= temporary.bits; break;
        case ASTTypeFloat: result.values[0] *= temporary.values[0]; break;
        case ASTTypeFloat4:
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
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: result.bits = (int)result.bits / (int)temporary.bits; break;
        case ASTTypeFloat: { float divisor = temporary.values[0]; result.values[0] /= divisor; break; }
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits == temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] == temporary.values[0]); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits != temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] != temporary.values[0]); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits > temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] > temporary.values[0]); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits < temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] < temporary.values[0]); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits >= temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] >= temporary.values[0]); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits <= temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] <= temporary.values[0]); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits && temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] && temporary.values[0]); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (static_cast<int>(result.type.flags)) {
        case ASTTypeInt: case ASTTypeBool: result.bits = (result.bits || temporary.bits); break;
        case ASTTypeFloat: result.bits = (result.values[0] != 0.0f || temporary.values[0] != 0.0f); break;
        case ASTTypeFloat4:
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
    result.type.flags = ASTTypeInt;
    if (TypeConvertForce(ValueInteger, *this, other, result, temporary))
        result.bits &= temporary.bits;
    return result;
}

Value Value::operator|(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeInt;
    if (TypeConvertForce(ValueInteger, *this, other, result, temporary))
        result.bits |= temporary.bits;
    return result;
}

MLGameString Value::ToString() const
{
    char buffer[64] = "";
    switch (static_cast<int>(type.flags)) {
    case ASTTypeInt:
    case ASTTypeBool:
        std::sprintf(buffer, "%d", bits);
        break;
    case ASTTypeFloat:
        std::sprintf(buffer, "%f", values[0]);
        break;
    case ASTTypeFloat4:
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
    if (first.type.flags == second.type.flags)
        return true;

    switch (static_cast<int>(left.type.flags)) {
    case ASTTypeInt: case ASTTypeBool:
        switch (static_cast<int>(right.type.flags)) {
        case ASTTypeInt: case ASTTypeBool:
            right.type.flags = ASTTypeInt;
            return true;
        case ASTTypeFloat:
            left.values[0] = (float)left.bits;
            left.type.flags = ASTTypeFloat;
            return true;
        }
        break;
    case ASTTypeFloat:
        switch (static_cast<int>(right.type.flags)) {
        case ASTTypeInt: case ASTTypeBool:
            right.values[0] = (float)right.bits;
            right.type.flags = ASTTypeFloat;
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
    if (first.type.flags == desired && second.type.flags == desired)
        return true;
    if (desired == ValueInteger) {
        switch (static_cast<int>(left.type.flags)) {
        case ASTTypeBool: left.type.flags = ASTTypeBool; break;
        case ASTTypeFloat: left.type.flags = ASTTypeFloat; left.bits = (int)left.values[0]; break;
        default: goto failure;
        }
        switch (static_cast<int>(right.type.flags)) {
        case ASTTypeBool: right.type.flags = ASTTypeBool; break;
        case ASTTypeFloat: right.type.flags = ASTTypeFloat; right.bits = (int)right.values[0]; break;
        default: goto failure;
        }
        return true;
    }
failure:
    return false;
}
