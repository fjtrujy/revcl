// Exercise the retained Value API independently of the compiler pipeline.
#include "Value.h"
#include "AST.h"
#include "NativeNumeric.h"
#include <climits>
#include <cfloat>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <limits>

#define CHECK(condition) do { if (!(condition)) { std::cerr << __FILE__ << ':' << __LINE__ << ": " << #condition << std::endl; std::abort(); } } while (0)

static Value Literal(unsigned kind, const char *text)
{
    ASTConstValExpr literal(1, Type(kind, false), MLGameString(text, false));
    Value result;
    result.Set(&literal);
    return result;
}

static void ExpectError(const Value &value)
{
    CHECK(value.type.flags == ASTTypeError);
    CHECK(value.bits == 0);
    CHECK(std::strcmp(value.ToString().c_str(), "") == 0);
}

static void ExpectInteger(const Value &value, int expected)
{
    CHECK(value.type.flags == ASTTypeInt);
    CHECK(value.bits == expected);
}

static void ExpectBool(const Value &value, bool expected)
{
    CHECK(value.type.flags == ASTTypeBool);
    CHECK(value.bits == static_cast<int>(expected));
    CHECK(std::strcmp(value.ToString().c_str(), expected ? "1" : "0") == 0);
}

static void NumericConversions()
{
    int signedValue = 42;
    unsigned unsignedValue = 42;
    float floatValue = 42.0f;
    CHECK(NativeNumeric::ParseInt("010", signedValue) && signedValue == 10);
    CHECK(NativeNumeric::ParseInt("-0x80000000", signedValue) && signedValue == INT_MIN);
    CHECK(NativeNumeric::ParseInt("+0X7FFFFFFF", signedValue) && signedValue == INT_MAX);
    CHECK(!NativeNumeric::ParseInt("0x80000000", signedValue) && signedValue == INT_MAX);
    CHECK(!NativeNumeric::ParseInt("0x", signedValue));
    CHECK(NativeNumeric::ParseUInt("0xFFFFFFFF", unsignedValue) && unsignedValue == UINT_MAX);
    CHECK(NativeNumeric::ParseUInt("4294967295", unsignedValue) && unsignedValue == UINT_MAX);
    CHECK(!NativeNumeric::ParseUInt("4294967296", unsignedValue) && unsignedValue == UINT_MAX);
    CHECK(!NativeNumeric::ParseUInt("-1", unsignedValue));
    CHECK(!NativeNumeric::ParseUInt("0x1junk", unsignedValue));
    CHECK(NativeNumeric::ParseFloat("1.25f", floatValue, true) && floatValue == 1.25f);
    CHECK(!NativeNumeric::ParseFloat("1.25f", floatValue) && floatValue == 1.25f);
    CHECK(NativeNumeric::ParseFloat("1e-999", floatValue) && floatValue == 0.0f);
    CHECK(!NativeNumeric::ParseFloat("1e999", floatValue) && floatValue == 0.0f);
    CHECK(!NativeNumeric::ParseFloat("1e39", floatValue));
    CHECK(!NativeNumeric::ParseFloat("nan", floatValue));
    CHECK(!NativeNumeric::ParseInt(0, signedValue));
    CHECK(!NativeNumeric::ParseUInt(0, unsignedValue));
    CHECK(!NativeNumeric::ParseFloat(0, floatValue));
}

static void Parsing()
{
    ExpectError(Value());
    ExpectInteger(Literal(ASTTypeInt, "-2147483648"), INT_MIN);
    ExpectInteger(Literal(ASTTypeInt, "2147483647"), INT_MAX);
    ExpectInteger(Literal(ASTTypeInt, " 42 \t"), 42);
    ExpectBool(Literal(ASTTypeBool, "true"), true);
    ExpectBool(Literal(ASTTypeBool, "false"), false);
    ExpectBool(Literal(ASTTypeBool, "2"), true);
    const char *invalidIntegers[] = { "", "-", "1x", "2147483648", "-2147483649", "999999999999999999999999999" };
    for (unsigned index = 0; index < sizeof invalidIntegers / sizeof *invalidIntegers; ++index)
        ExpectError(Literal(ASTTypeInt, invalidIntegers[index]));
    const char *invalidFloats[] = { "", "1x", "inf", "nan", "1e400", "1e39", "-1e39" };
    for (unsigned index = 0; index < sizeof invalidFloats / sizeof *invalidFloats; ++index)
        ExpectError(Literal(ASTTypeFloat, invalidFloats[index]));
    Value scalar = Literal(ASTTypeFloat, "-2.5e0");
    CHECK(scalar.type.flags == ASTTypeFloat && scalar.values[0] == -2.5f);
    Value vector = Literal(ASTTypeFloat4, "1, 2, 3, 4");
    CHECK(vector.type.flags == TypeFloat4WithComponents);
    for (int index = 0; index < 4; ++index) CHECK(vector.values[index] == index + 1);
    const char *invalidVectors[] = { "1", "1,2,3", "1,2,3,4,5", "1,,3,4", "1,2,3,", "1,2,3,4x", "1,2,nan,4" };
    for (unsigned index = 0; index < sizeof invalidVectors / sizeof *invalidVectors; ++index)
        ExpectError(Literal(ASTTypeFloat4, invalidVectors[index]));
    std::string longNumber = "1." + std::string(4096, '0');
    vector = Literal(ASTTypeFloat4, (longNumber + ",2,3,4").c_str());
    CHECK(vector.values[0] == 1.0f && vector.values[3] == 4.0f);
    ASTConstValExpr raw(1, Type(ASTTypeFloat4, false), MLGameString("1,2,3,4", false));
    raw.type.flags = ASTTypeFloat4;
    vector.Set(&raw);
    CHECK(vector.values[0] == 1.0f && vector.values[3] == 4.0f);
    vector.Set(static_cast<const ASTExpr *>(0));
    ExpectError(vector);
    ASTLValIDExpr name(1, MLGameString("unknown", false));
    scalar.Set(&name);
    ExpectError(scalar);
    ExpectError(Literal(ASTTypeInt | TypeArrayFlag, "1"));
    ExpectError(Literal(ASTTypeInt | TypeComponentX, "1"));
    ASTConstValExpr absent(1, Type(ASTTypeFloat, false), MLGameString());
    scalar.Set(&absent);
    ExpectError(scalar);
}

static void Arithmetic()
{
    Value max = Literal(ASTTypeInt, "2147483647"), min = Literal(ASTTypeInt, "-2147483648");
    Value one = Literal(ASTTypeInt, "1"), zero = Literal(ASTTypeInt, "0"), minus = Literal(ASTTypeInt, "-1");
    ExpectError(max + one);
    ExpectError(min - one);
    ExpectError(max * max);
    ExpectError(min / minus);
    ExpectError(one / zero);
    ExpectInteger(max - one, INT_MAX - 1);
    ExpectInteger(min + one, INT_MIN + 1);
    ExpectInteger(min / one, INT_MIN);
    ExpectInteger(Literal(ASTTypeInt, "7") / Literal(ASTTypeInt, "-2"), -3);
    ExpectInteger(Literal(ASTTypeInt, "7") * Literal(ASTTypeInt, "-2"), -14);
    Value scalar = Literal(ASTTypeFloat, "2.5");
    CHECK((one + scalar).values[0] == 3.5f);
    CHECK((scalar - one).values[0] == 1.5f);
    CHECK((scalar * scalar).values[0] == 6.25f);
    CHECK((scalar / scalar).values[0] == 1.0f);
    ExpectError(scalar / zero);
    Value huge = Literal(ASTTypeFloat, "3e38");
    ExpectError(huge + huge);
    ExpectError(huge * huge);
    Value vector = Literal(ASTTypeFloat4, "1,2,3,4");
    Value doubleVector = Literal(ASTTypeFloat4, "2,4,6,8");
    CHECK((vector + doubleVector).values[3] == 12.0f);
    CHECK((doubleVector - vector).values[2] == 3.0f);
    CHECK((vector * doubleVector).values[1] == 8.0f);
    CHECK((doubleVector / vector).values[0] == 2.0f);
    ExpectError(vector / Literal(ASTTypeFloat4, "1,2,0,4"));
    ExpectError(vector + scalar);
    ExpectError(one + Value());
}

static void Comparisons()
{
    Value a = Literal(ASTTypeFloat, "2"), b = Literal(ASTTypeInt, "1");
    ExpectBool(a > b, true);
    ExpectBool(a >= b, true);
    ExpectBool(a < b, false);
    ExpectBool(a <= b, false);
    ExpectBool(a == b, false);
    ExpectBool(a != b, true);
    ExpectBool(a && b, true);
    ExpectBool(a || Literal(ASTTypeInt, "0"), true);
    ExpectBool(b == Literal(ASTTypeBool, "true"), true);
    Value v = Literal(ASTTypeFloat4, "1,2,3,4"), w = Literal(ASTTypeFloat4, "2,3,4,5");
    ExpectBool(v < w, true);
    ExpectBool(v != w, true);
    ExpectBool(v == v, true);
    ExpectBool(v != Literal(ASTTypeFloat4, "1,3,4,5"), false); // historical all-lane inequality
    ExpectBool(v < Literal(ASTTypeFloat4, "2,3,4,0"), false);
    ExpectBool(v && w, true);
    ExpectBool(v || Literal(ASTTypeFloat4, "0,0,0,0"), true);
    ExpectError(v == a);
    ExpectError(Value() == Value());
}

static void CastsAndFormatting()
{
    Value a = Literal(ASTTypeInt, "7"), b = Literal(ASTTypeFloat, "2.9");
    ExpectInteger(a & b, 2);
    ExpectInteger(b | a, 7);
    ExpectInteger(a & Literal(ASTTypeBool, "true"), 1);
    ExpectError(a & Literal(ASTTypeFloat, "2147483648"));
    ExpectError(a | Literal(ASTTypeFloat, "-2147483904"));
    ExpectError(a & Literal(ASTTypeFloat, "1e30"));
    Value invalid; invalid.type = Type(ASTTypeFloat, false);
    invalid.values[0] = std::numeric_limits<float>::quiet_NaN();
    ExpectError(a & invalid);
    ExpectError(a + invalid);
    ExpectError(a == invalid);
    CHECK(!Value::TypeConvert(a, b, a, a));
    CHECK(!Value::TypeConvertForce(ValueInteger, a, b, a, a));
    Value left = a, right = b;
    CHECK(Value::TypeConvert(left, right, right, left));
    CHECK(left.type.flags == ASTTypeFloat && left.values[0] == 2.9f);
    CHECK(right.type.flags == ASTTypeFloat && right.values[0] == 7.0f);
    Value v; v.type = Type(ASTTypeFloat4, false);
    for (int index = 0; index < 4; ++index) v.values[index] = FLT_MAX;
    std::string formatted(v.ToString().c_str());
    CHECK(formatted.size() > 64);
    CHECK(std::strcmp(v.ToString().c_str(), formatted.c_str()) == 0);
    Value parsed = Literal(ASTTypeFloat4, formatted.c_str());
    CHECK(parsed.type.flags == TypeFloat4WithComponents);
    for (int index = 0; index < 4; ++index) CHECK(parsed.values[index] == FLT_MAX);
}

int main(int argc, char **argv)
{
    CHECK(argc == 2);
    const std::string scenario(argv[1]);
    if (scenario == "numeric-conversions") NumericConversions();
    else if (scenario == "parsing") Parsing();
    else if (scenario == "arithmetic") Arithmetic();
    else if (scenario == "comparisons") Comparisons();
    else if (scenario == "casts-formatting") CastsAndFormatting();
    else CHECK(false);
    return 0;
}
