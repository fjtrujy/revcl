#ifndef VUC_IR_KINDS_H
#define VUC_IR_KINDS_H

// AST and IR use different operator numbering. These are IR discriminants
// established by Translate.cpp constructors and the corresponding consumers.
// Fragment and operator discriminants use verified enum storage. Expression,
// statement and type nodes retain the original integer storage until their
// enum-typed variants preserve the complete historical ELF.
namespace IR {
enum TypeKind {
    TypeArray = 0, TypeUInt = 1, TypeInt = 2, TypeFloat4 = 3, TypeFloat = 4
};
enum ExprKind {
    ExprCall = 0, ExprMemory = 1, ExprIndexedRegister = 2, ExprRegister = 3,
    ExprUnary = 4, ExprBinary = 5, ExprConstant = 6, ExprLiteral = 7
};
enum BinaryOperatorKind {
    OpLogicalOr = 0, OpLogicalAnd = 1, OpLessEqual = 2, OpGreaterEqual = 3,
    OpLess = 4, OpGreater = 5, OpNotEqual = 6, OpEqual = 7,
    OpBitwiseOr = 8, OpBitwiseAnd = 9, OpDivide = 10, OpMultiply = 11,
    OpSubtract = 12, OpAdd = 13
};
enum UnaryOperatorKind {
    UnaryFloatCast = 0, UnaryFloat4Cast = 1, UnaryIntCast = 2,
    UnaryNegate = 3, UnaryLogicalNot = 4
};
enum StatementKind {
    StmtInlineAsm = 0, StmtSequence = 1, StmtJump = 2, StmtCall = 3,
    StmtAssign = 4, StmtFor = 5, StmtDo = 6, StmtIf = 7
};
enum FragmentKind { FragmentImport = 0, FragmentConstant = 1, FragmentFunction = 2 };
typedef char BinaryKindWidthCheck[sizeof(BinaryOperatorKind) == sizeof(int) ? 1 : -1];
typedef char UnaryKindWidthCheck[sizeof(UnaryOperatorKind) == sizeof(int) ? 1 : -1];
typedef char FragmentKindWidthCheck[sizeof(FragmentKind) == sizeof(int) ? 1 : -1];
}
#endif
