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
#include <stdexcept>
static MLGameString FormatInstruction(const char *format, va_list arguments)
{
    va_list copy;
    va_copy(copy, arguments);
    const int length = vsnprintf(0, 0, format, copy);
    va_end(copy);
    if (length < 0) throw std::runtime_error("Unable to format instruction");
    std::vector<char> line(static_cast<std::size_t>(length) + 1);
    vsnprintf(&line[0], line.size(), format, arguments);
    return MLGameString(&line[0], false);
}
#endif
#ifdef REVCL_VUC_NATIVE_ABI
static const std::size_t arenaHeader = sizeof(void *) * 2;
#else
static const std::size_t arenaHeader = 4;
#endif
struct InstrArena {
    char *currentChunk;
    InstrArena() {
        char *chunk = (char *)::operator new((0x2000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x2000 + arenaHeader)) = 0;
        currentChunk = chunk;
    }
    ~InstrArena() {
        while (currentChunk) {
            char *current = currentChunk;
            char *next = *(char **)(current + (0x2000 + arenaHeader));
            ::operator delete(current);
            currentChunk = next;
        }
    }
};
#include "Instruction.h"


InstrArena Instruction::instrData;
void InstructionList::Add(Instruction *instruction)
{
    instructions_.push_back(instruction);
}

void InstructionList::Add(const char *format, ...)
{
#ifdef REVCL_VUC_NATIVE_ABI
    va_list arguments;
    va_start(arguments, format);
    MLGameString text;
    try { text = FormatInstruction(format, arguments); }
    catch (...) { va_end(arguments); throw; }
    va_end(arguments);
    Instruction *instruction = new Instruction(text);
#else
    char line[1024];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(line, format, arguments);
    va_end(arguments);
    Instruction *instruction = new Instruction(MLGameString(line, false));
#endif
    instruction->kind = InstructionText;
    Add(instruction);
}

void InstructionList::AddB(const char *format, ...)
{
#ifdef REVCL_VUC_NATIVE_ABI
    va_list arguments;
    va_start(arguments, format);
    MLGameString text;
    try { text = FormatInstruction(format, arguments); }
    catch (...) { va_end(arguments); throw; }
    va_end(arguments);
    Instruction *instruction = new Instruction(text);
#else
    char line[1024];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(line, format, arguments);
    va_end(arguments);
    Instruction *instruction = new Instruction(MLGameString(line, false));
#endif
    instruction->kind = InstructionBranch;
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
        if (__builtin_expect(previous->kind == InstructionSourceComment, 0) && previous->sourceLine == line)
            return;
    }
    Instruction *instruction = new Instruction(MLGameString("", false));
    instruction->kind = InstructionSourceComment;
    instruction->sourceLine = line;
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
    for (std::vector<Instruction *>::iterator instruction = instructions_.begin();
         instruction != instructions_.end(); ++instruction)
        output << (*instruction)->ToString() << std::endl;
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
    if (*(char **)instrData.currentChunk + size > instrData.currentChunk + (0x2000 + arenaHeader)) {
        char *chunk = (char *)::operator new((0x2000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x2000 + arenaHeader)) = instrData.currentChunk;
        instrData.currentChunk = chunk;
    }
    char *result = *(char **)instrData.currentChunk;
    *(char **)instrData.currentChunk = result + size;
    return result;
}
