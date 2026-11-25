// Historical match-only context: authentic Binder neighbors before TryOpenFile.
#include "../src/BinderModuleFloat4Owner.cpp"
#include <fstream>

bool TryOpenFile(const char *path)
{
    std::ifstream input(path);
    if (!input.fail())
        return true;
    return false;
}
