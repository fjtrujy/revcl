#ifndef VUC_INSTRUCTION_H
#define VUC_INSTRUCTION_H
#include <cstddef>
#include <ostream>
#include <vector>
#include "MLGameString.h"
#include "MLHashTable.h"

struct InstrArena;

// The compiler owns both the instruction vector and its source-line table.
// Keep the full layout even in units that only emit or inspect instructions.
enum InstructionKind {
    InstructionText = 0,
    InstructionBranch = 1,
    InstructionLabel = 2,
    InstructionSourceComment = 3
};

typedef char InstructionKindWidthCheck[sizeof(InstructionKind) == sizeof(int) ? 1 : -1];

struct Instruction {
    MLGameString text;
    int sourceLine;
    InstructionKind kind;
    Instruction(const MLGameString &name) : text(name), kind(InstructionLabel) {}
    static InstrArena instrData;
    static void *operator new(std::size_t);
    const char *ToString();
};
class InstructionList {
public:
    void Add(Instruction *instruction);
    void Add(const char *format, ...);
    void AddB(const char *format, ...);
    void AddLineComment(int line);
    void GenerateImage(unsigned char *);
    void Print(std::ostream &output);
    void AddL(const MLGameString &name);
    static MLGameString GenTmp(const char *name);
    static MLGameString GenLabel(const char *name);
    std::vector<Instruction *> instructions_;
    MLHashTable<int,int,MLHashFun<int>,513> sourceLines;
};
#endif
