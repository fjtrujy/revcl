// Reconstructed VUC ASTNode.cpp translation unit: 64-KiB AST arena allocator
// and static teardown.
#include <iostream>
#include <new>
#include <cstddef>

struct ArenaMem {
    char *p;
    ArenaMem() {
        char *chunk = (char *)::operator new(0x10008);
        *(char **)chunk = chunk + 4;
        *(char **)(chunk + 0x10004) = 0;
        p = chunk;
    }
    ~ArenaMem() {
        while (p) {
            char *current = p;
            char *next = *(char **)(current + 0x10004);
            ::operator delete(current);
            p = next;
        }
    }
};

class ASTNode {
public:
    static ArenaMem mem;
    static void *operator new(std::size_t size);
};

ArenaMem ASTNode::mem;

void *ASTNode::operator new(std::size_t size)
{
    if (*(char **)mem.p + size > mem.p + 0x10004) {
        char *chunk = (char *)::operator new(0x10008);
        *(char **)chunk = chunk + 4;
        *(char **)(chunk + 0x10004) = mem.p;
        mem.p = chunk;
    }
    char *result = *(char **)mem.p;
    *(char **)mem.p = result + size;
    return result;
}
