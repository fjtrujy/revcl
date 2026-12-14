// Native-only ownership and exception-safety regression tests.
#include "ASTNodeList.h"
#include "ASTNode.h"
#include "CompilationStorage.h"
#include "MatchStack.h"
#include <cstdlib>

namespace {
void Check(bool condition) { if (!condition) std::abort(); }

struct Tracked {
    static int live;
    static int copiesBeforeThrow;
    int value;
    explicit Tracked(int n) : value(n) { ++live; }
    Tracked(const Tracked &other) : value(other.value)
    {
        if (copiesBeforeThrow == 0) throw 1;
        if (copiesBeforeThrow > 0) --copiesBeforeThrow;
        ++live;
    }
    ~Tracked() { --live; }
};
int Tracked::live = 0;
int Tracked::copiesBeforeThrow = -1;

struct ArenaObject : ASTNode {
    Tracked member;
    explicit ArenaObject(int value) : member(value) {}
};

void TestList()
{
    ASTNodeList<Tracked> items;
    for (int i = 0; i < 16; ++i) items.Add(Tracked(i));
    Check(Tracked::live == 16);
    // The source is in the old allocation when append triggers growth.
    items.Append(items[3]);
    Check(items.Size() == 17 && items[16].value == 3 && Tracked::live == 17);
    ASTNodeList<Tracked> parserCopy(items, true);
    ASTNodeList<Tracked> ordinaryCopy(items);
    Check(Tracked::live == 51);
    ordinaryCopy = ordinaryCopy;
    Check(ordinaryCopy.Size() == 17 && Tracked::live == 51);
    ordinaryCopy += ordinaryCopy;
    Check(ordinaryCopy.Size() == 34 && ordinaryCopy[33].value == 3);
    parserCopy = ASTNodeList<Tracked>();
    Check(parserCopy.Size() == 0 && Tracked::live == 51);
    Tracked::copiesBeforeThrow = 3;
    bool caught = false;
    try { items.Resize(64); } catch (int) { caught = true; }
    Tracked::copiesBeforeThrow = -1;
    Check(caught && items.Size() == 17 && items[16].value == 3 && Tracked::live == 51);
}

void TestCompilationStorage()
{
    for (int pass = 0; pass < 2; ++pass) {
        CompilationStorage storage;
        Tracked *plain = VUC_OWN(new Tracked(pass));
        ArenaObject *arena = VUC_OWN_AST(new ArenaObject(pass + 1));
        ASTNodeList<Tracked> *list = VUC_OWN(new ASTNodeList<Tracked>);
        list->Add(*plain);
        list->Add(arena->member);
        Check(Tracked::live == 4 && list->Size() == 2);
    }
    Check(Tracked::live == 0);
    try {
        CompilationStorage storage;
        VUC_OWN(new Tracked(0));
        VUC_OWN_AST(new ArenaObject(1));
        throw 1;
    } catch (int) {}
    Check(Tracked::live == 0);
}

void TestMatchStack()
{
    MatchStack stack;
    ASTNode nodes[40];
    for (int i = 0; i < 40; ++i) stack.Add(&nodes[i]);
    Check(stack.Size() == 40);
    for (int i = 39; i >= 0; --i) {
        Check(stack.Last() == &nodes[i]);
        stack.Pop();
    }
    Check(stack.Size() == 0);
}
}

int main()
{
    TestList();
    Check(Tracked::live == 0);
    TestCompilationStorage();
    TestMatchStack();
    return 0;
}
