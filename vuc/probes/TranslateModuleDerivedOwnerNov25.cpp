// Experimental C++03 VUC AST-module-to-IR translation.
// Native 12-byte ASTNodeList storage and source-verified fragment-list APIs.
#include <cstring>
#include "../src/MLGameString.h"

struct ASTVarDecl;
struct ASTDecl;

template <class T>
struct ASTNodeList {
    int length;
    int capacity;
    T *entries;

    ASTNodeList() { capacity=0; entries=0; length=0; }
    T &operator[](int i) { return entries[i]; }
    const T &operator[](int i) const { return entries[i]; }
    int Size() const { return length; }
    void Resize(int expanded){Resize(expanded,entries,length);}
    void Resize(int expanded,T *old,int previous) {
        entries=new T[expanded];
        if (old) __builtin_memcpy(entries,old,previous*sizeof(T));
        capacity=expanded;
        length=previous;
    }
    void Add(const T &item) {
        if(length>=capacity) Resize(capacity ? 2*capacity : 16);
        entries[length++]=item;
    }
    ASTNodeList(const ASTNodeList &other):length(0),capacity(0),entries(0) {if(other.capacity) Resize(other.capacity,other.entries,other.length);}
    ASTNodeList &operator=(const ASTNodeList &other) {if(other.capacity) Resize(other.capacity,other.entries,other.length); return *this;}
    ASTNodeList &operator+=(const ASTNodeList &other) {for(int i=0;i<other.length;++i) Add(other.entries[i]); return *this;}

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
    Module_Data() : Data() {}
};
struct OrdModule_Data : Module_Data {
    ASTNodeList<Fragment_Data *> fragments;
    virtual void zzzzMakeRTTIWork();
    explicit OrdModule_Data(const ASTNodeList<Fragment_Data *> &items)
        : Module_Data() { fragments=items; }
};
}

template <class T>
ASTNodeList<IR::Fragment_Data *> TranslateFragList(ASTNodeList<T> &list);

IR::Module_Data *Translate_Translate(ASTModule *module) {
    ASTNodeList<IR::Fragment_Data *> fragments=TranslateFragList(module->imports);
    fragments+=TranslateFragList(module->variables);
    fragments+=TranslateFragList(module->declarations);
    return new IR::OrdModule_Data(fragments);
}
