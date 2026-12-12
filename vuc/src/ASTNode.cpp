// Reconstructed VUC ASTNode.cpp translation unit: 64-KiB AST arena allocator
// and static teardown.
#include <iostream>
#include <new>
#include <cstddef>

#ifdef REVCL_VUC_NATIVE_ABI
static const std::size_t arenaHeader = sizeof(void *) * 2;
#else
static const std::size_t arenaHeader = 4;
#endif
struct ArenaMem {
    char *p;
    ArenaMem() {
        char *chunk = (char *)::operator new((0x10000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x10000 + arenaHeader)) = 0;
        p = chunk;
    }
    ~ArenaMem() {
        while (p) {
            char *current = p;
            char *next = *(char **)(current + (0x10000 + arenaHeader));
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
#ifdef REVCL_VUC_NATIVE_ABI
    const std::size_t alignment = sizeof(void *) * 2;
    size = (size + alignment - 1) & ~(alignment - 1);
    if (size > 0x10000) throw std::bad_alloc();
#endif
    if (*(char **)mem.p + size > mem.p + (0x10000 + arenaHeader)) {
        char *chunk = (char *)::operator new((0x10000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x10000 + arenaHeader)) = mem.p;
        mem.p = chunk;
    }
    char *result = *(char **)mem.p;
    *(char **)mem.p = result + size;
    return result;
}
