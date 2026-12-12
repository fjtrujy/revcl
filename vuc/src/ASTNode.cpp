// Reconstructed VUC ASTNode.cpp translation unit: 64-KiB AST arena allocator
// and static teardown.
#include <iostream>
#include <new>
#include <cstddef>

class ASTNode {
public:
    static char *mem;
    static void *operator new(std::size_t size);
};

char *ASTNode::mem;

void *ASTNode::operator new(std::size_t size)
{
    if (*(char **)mem + size > mem + 0x10004) {
        char *chunk = (char *)::operator new(0x10008);
        *(char **)chunk = chunk + 4;
        *(char **)(chunk + 0x10004) = mem;
        mem = chunk;
    }
    char *result = *(char **)mem;
    *(char **)mem = result + size;
    return result;
}

struct ArenaCleanup {
    ArenaCleanup() {
        char *chunk = (char *)::operator new(0x10008);
        *(char **)chunk = chunk + 4;
        *(char **)(chunk + 0x10004) = 0;
        ASTNode::mem = chunk;
    }
    ~ArenaCleanup() {
        while (ASTNode::mem) {
            char *current = ASTNode::mem;
            char *next = *(char **)(current + 0x10004);
            ::operator delete(current);
            ASTNode::mem = next;
        }
    }
};

static ArenaCleanup cleanup;
