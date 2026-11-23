// Experimental C++03 VUC AST-module-to-IR translation.
// Native 12-byte ASTNodeList storage and source-verified fragment-list APIs.
#include <cstring>
#include "MLGameString.h"

struct ASTVarDecl;
struct ASTDecl;

template <class T>
struct ASTNodeList {
    int length;
    int capacity;
    T *entries;

    ASTNodeList(): length(0), capacity(0), entries(0) {}
    inline __attribute__((always_inline))
    ASTNodeList(const ASTNodeList &other): length(0), capacity(0), entries(0) {
        if (other.capacity) {
            entries = new T[other.capacity];
            if (other.entries)
                std::memcpy(entries, other.entries, other.length * sizeof(T));
            length = other.length;
            capacity = other.capacity;
        }
    }
    inline __attribute__((always_inline)) void Add(const T &value) {
        if (length >= capacity) {
            int next = capacity ? capacity * 2 : 16;
            T *data = new T[next];
            if (entries)
                std::memcpy(data, entries, length * sizeof(T));
            entries = data;
            capacity = next;
        }
        entries[length++] = value;
    }
};

struct ASTModule {
    unsigned header[2];
    ASTNodeList<MLGameString> imports;
    ASTNodeList<ASTVarDecl *> variables;
    ASTNodeList<ASTDecl *> declarations;
};

namespace IR {
struct Fragment_Data;
struct Data {
    virtual void zzzzMakeRTTIWork();
    int kind;
    Data() : kind(0) {}
};
struct Module_Data : Data {
    virtual void zzzzMakeRTTIWork();
    ASTNodeList<Fragment_Data *> fragments;
    explicit Module_Data(const ASTNodeList<Fragment_Data *> &items)
        : Data(), fragments(items) {}
};
struct OrdModule_Data : Module_Data {
    virtual void zzzzMakeRTTIWork();
    explicit OrdModule_Data(const ASTNodeList<Fragment_Data *> &items)
        : Module_Data(items) {}
};
}

template <class T>
ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &list);

IR::Module_Data *Translate_Translate(ASTModule *module)
{
    ASTNodeList<IR::Fragment_Data *> fragments =
        TranslateFragList(module->imports);
    {
        ASTNodeList<IR::Fragment_Data *> variables =
            TranslateFragList(module->variables);
        for (int i = 0; i < variables.length; ++i)
            fragments.Add(variables.entries[i]);
    }
    {
        ASTNodeList<IR::Fragment_Data *> declarations =
            TranslateFragList(module->declarations);
        for (int i = 0; i < declarations.length; ++i)
            fragments.Add(declarations.entries[i]);
    }

    return new IR::OrdModule_Data(fragments);
}
