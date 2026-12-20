#ifndef VUC_IR_KINDS_H
#define VUC_IR_KINDS_H

// AST and IR use different operator numbering. These are IR discriminants
// established by Translate.cpp constructors and the corresponding consumers.
// All six base constructors accept their discriminant enums. Fragment and
// operator fields use verified enum storage; expression, statement and type
// fields retain the original integer storage to preserve historical codegen.
namespace IR
{
// Assembly channel masks are distinct from the AST's shifted component bits.
// Zero requests no explicit suffix; a full mask also emits no suffix.
enum ChannelMask
{
    ChannelNone = 0,
    ChannelX = 1,
    ChannelY = 2,
    ChannelZ = 4,
    ChannelW = 8,
    ChannelAll = ChannelX | ChannelY | ChannelZ | ChannelW
};
enum TypeKind
{
    TypeArray = 0,
    TypeUInt = 1,
    TypeInt = 2,
    TypeFloat4 = 3,
    TypeFloat = 4
};
enum ExprKind
{
    ExprCall = 0,
    ExprMemory = 1,
    ExprIndexedRegister = 2,
    ExprRegister = 3,
    ExprUnary = 4,
    ExprBinary = 5,
    ExprConstant = 6,
    ExprLiteral = 7
};
enum BinaryOperatorKind
{
    OpLogicalOr = 0,
    OpLogicalAnd = 1,
    OpLessEqual = 2,
    OpGreaterEqual = 3,
    OpLess = 4,
    OpGreater = 5,
    OpNotEqual = 6,
    OpEqual = 7,
    OpBitwiseOr = 8,
    OpBitwiseAnd = 9,
    OpDivide = 10,
    OpMultiply = 11,
    OpSubtract = 12,
    OpAdd = 13
};
enum UnaryOperatorKind
{
    UnaryFloatCast = 0,
    UnaryFloat4Cast = 1,
    UnaryIntCast = 2,
    UnaryNegate = 3,
    UnaryLogicalNot = 4
};
enum StatementKind
{
    StmtInlineAsm = 0,
    StmtSequence = 1,
    StmtJump = 2,
    StmtCall = 3,
    StmtAssign = 4,
    StmtFor = 5,
    StmtDo = 6,
    StmtIf = 7
};
enum FragmentKind
{
    FragmentImport = 0,
    FragmentConstant = 1,
    FragmentFunction = 2
};
typedef char BinaryKindWidthCheck[sizeof(BinaryOperatorKind) == sizeof(int) ? 1 : -1];
typedef char UnaryKindWidthCheck[sizeof(UnaryOperatorKind) == sizeof(int) ? 1 : -1];
typedef char FragmentKindWidthCheck[sizeof(FragmentKind) == sizeof(int) ? 1 : -1];
} // namespace IR
#endif
