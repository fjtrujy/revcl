#include "AST.h"
// Reconstructed VUC InlineAsm.cpp translation unit.
#include <iostream>
#include <vector>
#include <cstring>
#ifdef REVCL_VUC_NATIVE_ABI
#include <string>
#endif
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
#ifdef REVCL_VUC_NATIVE_ABI
    const std::string source(stmt->Text());
    std::string::size_type start=0;
    while (start < source.size()) {
        std::string::size_type end=source.find('\n', start);
        if (end==std::string::npos) end=source.size();
        std::string::size_type cursor=source.find_first_not_of(" \t",start);
        if (cursor < end) {
            // Skip the mnemonic, then bind whole operand names. A dot
            // introduces a register component suffix, not a second symbol.
            cursor=source.find_first_of(" \t",cursor);
            while (cursor < end) {
                cursor=source.find_first_not_of(" \t,[",cursor);
                if (cursor>=end) break;
                if (source[cursor]=='.') {
                    ++cursor;
                    while (cursor<end && source[cursor]!=' ' && source[cursor]!='\t' &&
                           source[cursor]!=',' && source[cursor]!='[' && source[cursor]!='.') ++cursor;
                    continue;
                }
                std::string::size_type stop=source.find_first_of(" \t,.[",cursor);
                if (stop>end) stop=end;
                std::string operand=source.substr(cursor,stop-cursor);
                SymbolTableEntry *entry=symbols.Find(MLGameString(operand.c_str(),false),false);
                if (entry) stmt->Variables().push_back(AsmVariable(static_cast<int>(cursor),entry));
                cursor=stop;
            }
        }
        start=end+1;
    }
#else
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
#endif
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
#ifdef REVCL_VUC_NATIVE_ABI
    if (!vars.empty()) {
        const std::string text(source.c_str());
        std::string replaced;
        std::string::size_type previous=0;
        for (std::vector<AsmVariable>::const_iterator variable=vars.begin(); variable!=vars.end(); ++variable) {
            const std::string::size_type offset=static_cast<std::string::size_type>(variable->offset);
            // Binder supplies monotonically ordered offsets into the source.
            if (offset<previous || offset>=text.size()) continue;
            replaced.append(text,previous,offset-previous);
            replaced.append(variable->symbol->registerName.c_str());
            previous=offset+VariableLength(text.c_str()+offset);
        }
        replaced.append(text,previous,std::string::npos);
        source=MLGameString(replaced.c_str(),false);
    }
    const std::string text(source.c_str());
    std::string::size_type cursor=0;
    while (cursor<text.size()) {
        cursor=text.find_first_not_of(" \t\n",cursor);
        if (cursor==std::string::npos) break;
        std::string::size_type end=text.find('\n',cursor);
        if (end==std::string::npos) end=text.size();
        std::string normalized;
        while (cursor<end) {
            std::string::size_type stop=text.find_first_of(" \t\n",cursor);
            if (stop>end) stop=end;
            normalized.append(text,cursor,stop-cursor);
            normalized+=' ';
            cursor=text.find_first_not_of(" \t",stop);
        }
        instructions.Add("%s",normalized.c_str());
        cursor=end+1;
    }
#else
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
#endif
}

