#include <iostream>
#include <new>
// Byte-exact VUC Instruction arena cleanup at 0x08051980.
// Preserve the genuine Instruction and InstructionList compilation context.
#include <vector>
#include <ostream>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "MLGameString.h"
#ifdef REVCL_VUC_NATIVE_ABI
static const std::size_t arenaHeader = sizeof(void *) * 2;
#else
static const std::size_t arenaHeader = 4;
#endif
struct InstrArena {
    char *p;
    InstrArena() {
        char *chunk = (char *)::operator new((0x2000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x2000 + arenaHeader)) = 0;
        p = chunk;
    }
    ~InstrArena() {
        while (p) {
            char *current = p;
            char *next = *(char **)(current + (0x2000 + arenaHeader));
            ::operator delete(current);
            p = next;
        }
    }
};
struct Instruction {
    MLGameString text;
    int reserved;
    int kind;
    Instruction(const MLGameString &name) : text(name), kind(2) {}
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
};

InstrArena Instruction::instrData;
void InstructionList::Add(Instruction *instruction)
{
    instructions_.push_back(instruction);
}

void InstructionList::Add(const char *format, ...)
{
    char line[1024];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(line, format, arguments);
    va_end(arguments);
    Instruction *instruction = new Instruction(MLGameString(line, false));
    instruction->kind = 0;
    Add(instruction);
}

void InstructionList::AddB(const char *format, ...)
{
    char line[1024];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(line, format, arguments);
    va_end(arguments);
    Instruction *instruction = new Instruction(MLGameString(line, false));
    instruction->kind = 1;
    Add(instruction);
}

void InstructionList::AddL(const MLGameString &name)
{
    Add(new Instruction(name));
}

void InstructionList::AddLineComment(int line)
{
    if (instructions_.size()) {
        Instruction *previous = instructions_[instructions_.size() - 1];
        if (__builtin_expect(previous->kind == 3, 0) && previous->reserved == line)
            return;
    }
    Instruction *instruction = new Instruction(MLGameString("", false));
    instruction->kind = 3;
    instruction->reserved = line;
    Add(instruction);
}

void InstructionList::GenerateImage(unsigned char *) {}

MLGameString InstructionList::GenLabel(const char *name)
{
    static int id = 1;
    MLTempString temporary("L_%03d_%s\\@:", id++, name);
    return MLGameString(temporary);
}

MLGameString InstructionList::GenTmp(const char *name)
{
    static int id = 1;
    MLTempString temporary("%s_%03d", name, id++);
    return MLGameString(temporary);
}

void InstructionList::Print(std::ostream &output)
{
    for (std::vector<Instruction *>::iterator it = instructions_.begin();
         it != instructions_.end(); ++it)
        output << (*it)->ToString() << std::endl;
}

const char *Instruction::ToString()
{
    return text.c_str();
}

void *Instruction::operator new(std::size_t size)
{
#ifdef REVCL_VUC_NATIVE_ABI
    const std::size_t alignment = sizeof(void *) * 2;
    size = (size + alignment - 1) & ~(alignment - 1);
    if (size > 0x2000) throw std::bad_alloc();
#endif
    if (*(char **)instrData.p + size > instrData.p + (0x2000 + arenaHeader)) {
        char *chunk = (char *)::operator new((0x2000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x2000 + arenaHeader)) = instrData.p;
        instrData.p = chunk;
    }
    char *result = *(char **)instrData.p;
    *(char **)instrData.p = result + size;
    return result;
}
