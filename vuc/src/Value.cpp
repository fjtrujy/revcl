#include "AST.h"
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "MLGameString.h"

extern "C" long __strtol_internal(const char *, char **, int, int);
extern "C" double __strtod_internal(const char *, char **, int);

#include "Value.h"
#ifdef REVCL_VUC_NATIVE_ABI
#include <cerrno>
#include <climits>
#include <cfloat>
#include <cmath>
#include <cctype>
#endif

Value::Value() : type(0, false)
{
#ifdef REVCL_VUC_NATIVE_ABI
    for (int index = 0; index < 4; ++index) values[index] = 0.0f;
#endif
}

#ifdef REVCL_VUC_NATIVE_ABI
static unsigned ValueKind(const Type &type)
{
    const unsigned kind = type.flags & ~static_cast<unsigned>(TypeComponents);
    if (kind == ASTTypeFloat4) return kind;
    if (kind >= ASTTypeInt && kind <= ASTTypeFloat && type.flags == kind) return kind;
    return ASTTypeError;
}

static bool ReadInteger(const char *text, int &value)
{
    char *end = 0;
    errno = 0;
    const long parsed = std::strtol(text, &end, 10);
    if (end == text || errno == ERANGE || parsed < INT_MIN || parsed > INT_MAX) return false;
    while (std::isspace(static_cast<unsigned char>(*end))) ++end;
    if (*end) return false;
    value = static_cast<int>(parsed);
    return true;
}

static bool ReadFloat(const char *&text, float &value)
{
    char *end = 0;
    errno = 0;
    const double parsed = std::strtod(text, &end);
    if (end == text || errno == ERANGE || !std::isfinite(parsed) || parsed > FLT_MAX || parsed < -FLT_MAX)
        return false;
    value = static_cast<float>(parsed);
    text = end;
    while (std::isspace(static_cast<unsigned char>(*text))) ++text;
    return true;
}

static bool FloatToInteger(float value, int &result)
{
    const double wide = value;
    if (!std::isfinite(wide) || wide < static_cast<double>(INT_MIN) || wide > static_cast<double>(INT_MAX)) return false;
    result = static_cast<int>(value);
    return true;
}

static Value IntegerResult(long long value)
{
    Value result;
    if (value >= INT_MIN && value <= INT_MAX) {
        result.type = Type(ASTTypeInt, false);
        result.bits = static_cast<int>(value);
    }
    return result;
}

static bool ValidFloatResult(const Value &value)
{
    const unsigned kind = ValueKind(value.type);
    const int count = kind == ASTTypeFloat4 ? 4 : kind == ASTTypeFloat ? 1 : 0;
    for (int index = 0; index < count; ++index)
        if (!std::isfinite(value.values[index])) return false;
    return true;
}
#endif

// Only native dispatch strips the original XYZW component mask.
#ifdef REVCL_VUC_NATIVE_ABI
#define VUC_VALUE_KIND(type) ValueKind(type)
#else
#define VUC_VALUE_KIND(type) static_cast<int>((type).flags)
#endif

void Value::Set(const ASTExpr *expr)
{
#ifdef REVCL_VUC_NATIVE_ABI
    *this = Value();
    if (!expr) return;
#endif
    if (expr->kind == ASTExpr::Constant)
        Set((const ASTConstValExpr *)expr);
    else if (expr->kind == ASTExpr::LValue)
        Set((const ASTLValExpr *)expr);
}

void Value::Set(const ASTConstValExpr *expression)
{
#ifdef REVCL_VUC_NATIVE_ABI
    *this = Value();
    if (!expression) return;
    const unsigned kind = ValueKind(expression->type);
    if (!kind || expression->value == MLGameString()) return;
    const char *text = expression->value.c_str();
    Value parsed;
    switch (kind) {
    case ASTTypeInt:
        if (!ReadInteger(text, parsed.bits)) return;
        break;
    case ASTTypeBool:
        if (std::strcmp(text, "true") == 0) parsed.bits = 1;
        else if (std::strcmp(text, "false") == 0) parsed.bits = 0;
        else if (!ReadInteger(text, parsed.bits)) return;
        else parsed.bits = parsed.bits != 0;
        break;
    case ASTTypeFloat:
    case ASTTypeFloat4: {
        const int count = kind == ASTTypeFloat4 ? 4 : 1;
        for (int index = 0; index < count; ++index) {
            if (!ReadFloat(text, parsed.values[index])) return;
            if (index + 1 < count) {
                if (*text != ',') return;
                ++text;
            }
        }
        if (*text) return;
        break;
    }
    default: return;
    }
    parsed.type = expression->type;
    *this = parsed;
#else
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
#endif
}

void Value::Set(const ASTLValExpr *)
{
#ifdef REVCL_VUC_NATIVE_ABI
    // A symbol reference cannot be evaluated without its environment.
    *this = Value();
#endif
}

Value Value::operator+(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
        case ASTTypeInt:
#ifdef REVCL_VUC_NATIVE_ABI
            return IntegerResult(static_cast<long long>(result.bits) + temporary.bits);
#else
        result.bits += temporary.bits; break;
#endif
        case ASTTypeFloat: result.values[0] += temporary.values[0]; break;
        case ASTTypeFloat4:
            result.values[0] += temporary.values[0];
            result.values[1] += temporary.values[1];
            result.values[2] += temporary.values[2];
            result.values[3] += temporary.values[3];
            break;
        }
    }
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    if (!ValidFloatResult(result) || ValueKind(result.type) == ASTTypeBool) return Value();
#endif
    return result;
}

Value Value::operator-(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
        case ASTTypeInt:
#ifdef REVCL_VUC_NATIVE_ABI
            return IntegerResult(static_cast<long long>(result.bits) - temporary.bits);
#else
        result.bits -= temporary.bits; break;
#endif
        case ASTTypeFloat: result.values[0] -= temporary.values[0]; break;
        case ASTTypeFloat4:
            result.values[0] -= temporary.values[0];
            result.values[1] -= temporary.values[1];
            result.values[2] -= temporary.values[2];
            result.values[3] -= temporary.values[3];
            break;
        }
    }
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    if (!ValidFloatResult(result) || ValueKind(result.type) == ASTTypeBool) return Value();
#endif
    return result;
}

Value Value::operator*(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
        case ASTTypeInt:
#ifdef REVCL_VUC_NATIVE_ABI
            return IntegerResult(static_cast<long long>(result.bits) * temporary.bits);
#else
        result.bits *= temporary.bits; break;
#endif
        case ASTTypeFloat: result.values[0] *= temporary.values[0]; break;
        case ASTTypeFloat4:
            result.values[0] *= temporary.values[0];
            result.values[1] *= temporary.values[1];
            result.values[2] *= temporary.values[2];
            result.values[3] *= temporary.values[3];
            break;
        }
    }
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    if (!ValidFloatResult(result) || ValueKind(result.type) == ASTTypeBool) return Value();
#endif
    return result;
}

Value Value::operator/(const Value &other) const
{
    Value result;
    Value temporary;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
        case ASTTypeInt:
#ifdef REVCL_VUC_NATIVE_ABI
            if (temporary.bits == 0) return Value();
            return IntegerResult(static_cast<long long>(result.bits) / temporary.bits);
#else
        result.bits = (int)result.bits / (int)temporary.bits; break;
#endif
        case ASTTypeFloat: { float divisor = temporary.values[0]; result.values[0] /= divisor; break; }
        case ASTTypeFloat4:
            result.values[0] *= 1.0f / temporary.values[0];
            result.values[1] *= 1.0f / temporary.values[1];
            result.values[2] *= 1.0f / temporary.values[2];
            result.values[3] *= 1.0f / temporary.values[3];
            break;
        }
    }
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    if (!ValidFloatResult(result) || ValueKind(result.type) == ASTTypeBool) return Value();
#endif
    return result;
}

Value Value::operator==(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator!=(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator>(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator<(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator>=(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator<=(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator&&(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator||(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeBool;
    if (TypeConvert(*this, other, result, temporary)) {
        switch (VUC_VALUE_KIND(result.type)) {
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
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeBool, false);
#endif
    return result;
}

Value Value::operator&(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeInt;
    if (TypeConvertForce(ValueInteger, *this, other, result, temporary))
        result.bits &= temporary.bits;
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeInt, false);
#endif
    return result;
}

Value Value::operator|(const Value &other) const
{
    Value result;
    Value temporary;
    result.type.flags = ASTTypeInt;
    if (TypeConvertForce(ValueInteger, *this, other, result, temporary))
        result.bits |= temporary.bits;
#ifdef REVCL_VUC_NATIVE_ABI
    else return Value();
    result.type = Type(ASTTypeInt, false);
#endif
    return result;
}

MLGameString Value::ToString() const
{
#ifdef REVCL_VUC_NATIVE_ABI
    switch (ValueKind(type)) {
    case ASTTypeInt:
    case ASTTypeBool: return MLGameString(MLTempString("%d", bits));
    case ASTTypeFloat: return MLGameString(MLTempString("%f", values[0]));
    case ASTTypeFloat4: return MLGameString(MLTempString("%f,%f,%f,%f", values[0], values[1], values[2], values[3]));
    default: return MLGameString("", false);
    }
#else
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
#endif
}

bool Value::TypeConvert(const Value &first, const Value &second,
                        Value &left, Value &right)
{
#ifdef REVCL_VUC_NATIVE_ABI
    // Copy inputs before writing outputs: callers may pass aliased operands.
    Value convertedLeft = first, convertedRight = second;
    const unsigned leftKind = ValueKind(convertedLeft.type), rightKind = ValueKind(convertedRight.type);
    if (!leftKind || !rightKind || !ValidFloatResult(convertedLeft) || !ValidFloatResult(convertedRight)) return false;
    if (&left == &right) return false;
    if (leftKind == rightKind) {
        left = convertedLeft; right = convertedRight; return true;
    }
    if (leftKind == ASTTypeFloat4 || rightKind == ASTTypeFloat4) return false;
    if (leftKind == ASTTypeFloat || rightKind == ASTTypeFloat) {
        if (leftKind != ASTTypeFloat) convertedLeft.values[0] = static_cast<float>(convertedLeft.bits);
        if (rightKind != ASTTypeFloat) convertedRight.values[0] = static_cast<float>(convertedRight.bits);
        convertedLeft.type = convertedRight.type = Type(ASTTypeFloat, false);
    } else convertedLeft.type = convertedRight.type = Type(ASTTypeInt, false);
    left = convertedLeft; right = convertedRight;
    return true;
#else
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
#endif
}

bool Value::TypeConvertForce(const TypeID desired, const Value &first,
                             const Value &second, Value &left, Value &right)
{
#ifdef REVCL_VUC_NATIVE_ABI
    if (desired != ValueInteger || &left == &right) return false;
    Value convertedLeft = first, convertedRight = second;
    Value *operands[] = { &convertedLeft, &convertedRight };
    for (int index = 0; index < 2; ++index) {
        Value &operand = *operands[index];
        switch (ValueKind(operand.type)) {
        case ASTTypeInt: case ASTTypeBool: break;
        case ASTTypeFloat: {
            int converted;
            if (!FloatToInteger(operand.values[0], converted)) return false;
            operand.bits = converted;
            break;
        }
        default: return false;
        }
        operand.type = Type(ASTTypeInt, false);
    }
    left = convertedLeft; right = convertedRight;
    return true;
#else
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
#endif
}
