#include "AST.h"
// Reconstructed VUC InlineAsm.cpp translation unit.
#include <iostream>
#include <vector>
#include <cstring>
#include "MLGameString.h"

// SymbolTableEntry's register name follows two Type records, the source
// name and the parameter vector (not a fixed 48-byte prefix on LP64).
#include "Type.h"

#include "SymbolTableEntry.h"

#include "Instruction.h"


#include "ASTNode.h"


#include "SymbolTable.h"

struct ScannerBuffer {
    char bytes[1024];
    operator char *() { return bytes; }
    operator const char *() const { return bytes; }
};
static ScannerBuffer line = {}, word = {};
static int currentPosition;
static int linePosition;
static int wordPosition;

static const char *GetNextWord(const char *input)
{
    for (;;) {
        char character = *input;
        switch (character) {
        case '\t': case '\n': case ' ':
            break;
        case '\0':
        default:
            goto start;
        }
        ++currentPosition;
        ++input;
    }
start:
    wordPosition = currentPosition;
    char *dest = word;
    for (;;) {
        char character = *input;
        switch (character) {
        case '\0': case '\t': case ' ': case ',': case '.': case '[':
            goto done;
        default:
            break;
        }
        *dest = character;
        ++currentPosition;
        ++input;
        ++dest;
    }
done:
    *dest = 0;
    return input;
}

static inline __attribute__((always_inline)) const char *SkipSpace(const char *input) {
    for (;;) {
        char character = *input;
        switch (character) {
        case '\t': case '\n': case ' ': break;
        case '\0': default: return input;
        }
        ++currentPosition; ++input;
    }
}
static inline __attribute__((always_inline)) const char *GetNextLine(const char *input) {
    input = SkipSpace(input);
    linePosition = currentPosition;
    char *dest = line;
    for (;;) {
        char character = *input;
        switch (character) {
        case '\0': case '\n': goto done;
        default: break;
        }
        *dest = character; ++currentPosition; ++input; ++dest;
    }
done:
    *dest = 0; return input;
}
static inline __attribute__((always_inline)) const char *SkipMnemonic(const char *input) {
    currentPosition = linePosition;
    goto test;
    for (;;) {
        ++currentPosition; ++input;
    test:
        char character = *input;
        switch (character) {
        case '\0': case '\t': case ' ': goto done;
        default: break;
        }
    }
done:
    ++currentPosition;
    return input + 1;
}
static inline __attribute__((always_inline)) const char *SkipDelimiters(const char *input) {
    for (;;) {
        char character = *input;
        switch (character) {
        case ',': case '[': break;
        default: return input;
        }
        ++currentPosition; ++input;
    }
}
static inline __attribute__((always_inline)) void BindWord(ASTAsmStmt *stmt, SymbolTable &symbols) {
    SymbolTableEntry *entry = symbols.Find(MLGameString(static_cast<const char *>(word), false), false);
    if (entry) {
        stmt->Variables().push_back(AsmVariable(wordPosition, entry));
    }
}
static inline int WordLength(const char *input)
{
    int length = 0;
    for (;;) {
        switch (input[length]) {
        case ' ': case '\t': case '\n': case 0: return length;
        default: ++length;
        }
    }
}
static inline int VariableLength(const char *input)
{
    int length = 0;
    for (;;) {
        switch (input[length]) {
        case ',': case '.': case '[': case ' ': case '\t': case '\n': case 0: return length;
        default: ++length;
        }
    }
}

void BindInlineAsm(ASTAsmStmt *stmt, SymbolTable &symbols) {
    const char *input = stmt->Text();
    currentPosition = 0;
    memset(&line, 0, sizeof(line));
    memset(&word, 0, sizeof(word));
    for (;;) {
        input = GetNextLine(input);
        if (!line.bytes[0]) break;
        const char *operand = SkipMnemonic(line);
        goto test_operand;
        do {
            operand = GetNextWord(operand);
            BindWord(stmt, symbols);
            operand = SkipSpace(SkipDelimiters(operand));
        test_operand:;
        } while (*operand);
    }
}

static inline const char *SkipWhitespace(const char *input)
{
    for (;;) {
        char character = *input;
        switch (character) {
        case '\t': case '\n': case ' ': break;
        case '\0': default: goto done;
        }
        ++currentPosition;
        ++input;
    }
done:
    return input;
}
static inline const char *GetNextLineGen(const char *input) {
    input = SkipWhitespace(input);
    linePosition = currentPosition;
    char *dest = line;
    for (;;) {
        char character = *input;
        if (character == 0 || character == '\n') break;
        *dest = character; ++currentPosition; ++input; ++dest;
    }
    *dest = 0; return input;
}
void GenInlineAsm(MLGameString &source, std::vector<AsmVariable> &vars,
                  InstructionList &instructions)
{
    char buffer[1024];
    if (!vars.empty()) {
        const char *text = source.c_str();
        char *dest = buffer;
        int previous = 0;
        for (std::vector<AsmVariable>::iterator variable = vars.begin();
             variable != vars.end(); ++variable) {
            AsmVariable &var = *variable;
            std::memcpy(dest, text + previous, var.offset - previous);
            dest += var.offset - previous;
            const char *reg = var.symbol->registerName.c_str();
            int size = std::strlen(reg);
            std::memcpy(dest, reg, size);
            dest += size;
            int length = VariableLength(text + var.offset);
            previous = var.offset + length;
        }
        int size = std::strlen(text) - previous;
        std::memcpy(dest, text + previous, size);
        dest[size] = 0;
        source = MLGameString(buffer, false);
    }
    const char *input = source.c_str();
    for (;;) {
        input = GetNextLineGen(input);
        if (!line.bytes[0]) break;
        {
            const char *token = line;
            char *out = buffer;
            for (;;) {
                token = SkipWhitespace(token);
                int length = WordLength(token);
                if (!length) break;
                std::memcpy(out, token, length);
                out += length;
                *out++ = ' ';
                token += length;
            }
            *out = 0;
        }
        std::strcpy(line, buffer);
        instructions.Add("%s", line.bytes);
    }
}

