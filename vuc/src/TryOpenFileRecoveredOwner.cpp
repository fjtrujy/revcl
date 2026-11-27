// Historical match-only owner for byte-exact TryOpenFile (0x0804ca30).
// Keep the real preceding binder bodies in original order. This owner overlaps
// BindASTDeclRecoveredOwner.cpp and must not be linked with it.
#include <fstream>
#include "BindASTDeclRecoveredOwner.cpp"

bool TryOpenFile(const char *path)
{
    std::ifstream input(path);
    if (!input.fail()) return true;
    return false;
}
