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
    char *currentChunk;
    ArenaMem() {
        char *chunk = (char *)::operator new((0x10000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x10000 + arenaHeader)) = 0;
        currentChunk = chunk;
    }
    ~ArenaMem() {
        while (currentChunk) {
            char *current = currentChunk;
            char *next = *(char **)(current + (0x10000 + arenaHeader));
            ::operator delete(current);
            currentChunk = next;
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
    if (*(char **)mem.currentChunk + size > mem.currentChunk + (0x10000 + arenaHeader)) {
        char *chunk = (char *)::operator new((0x10000 + arenaHeader + sizeof(char *)));
        *(char **)chunk = chunk + arenaHeader;
        *(char **)(chunk + (0x10000 + arenaHeader)) = mem.currentChunk;
        mem.currentChunk = chunk;
    }
    char *result = *(char **)mem.currentChunk;
    *(char **)mem.currentChunk = result + size;
    return result;
}
