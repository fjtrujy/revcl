#ifndef VUC_TYPE_FLAGS_H
#define VUC_TYPE_FLAGS_H

// Parser/semantic type IDs and flag encoding, separate from the IR kind domain.
enum ASTTypeKind {
    ASTTypeError = 0,
    ASTTypeInt = 1,
    ASTTypeBool = 2,
    ASTTypeFloat = 3,
    ASTTypeFloat4 = 4,
    ASTTypeFunction = 5,
    ASTTypeVoid = 6
};

// The original encoding stores the array flag at bit 8 and XYZW at bits 10-13.
enum TypeFlagShift { TypeArrayShift = 8, TypeComponentShift = 10 };
enum TypeFlag {
    TypeArrayFlag = 0x100,
    TypeComponentX = 0x400,
    TypeComponentY = 0x800,
    TypeComponentZ = 0x1000,
    TypeComponentW = 0x2000,
    TypeComponents = TypeComponentX | TypeComponentY | TypeComponentZ | TypeComponentW,
    TypeFloat4WithComponents = TypeComponents | ASTTypeFloat4
};

#endif
