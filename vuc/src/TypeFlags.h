#ifndef VUC_TYPE_FLAGS_H
#define VUC_TYPE_FLAGS_H

// Parser/semantic type flag encoding, separate from the IR kind domain.
enum TypeFlag {
    TypeArrayFlag = 0x100,
    TypeComponentX = 0x400,
    TypeComponentY = 0x800,
    TypeComponentZ = 0x1000,
    TypeComponentW = 0x2000,
    TypeComponents = TypeComponentX | TypeComponentY | TypeComponentZ | TypeComponentW,
    TypeFloat4WithComponents = TypeComponents | 4
};

#endif
