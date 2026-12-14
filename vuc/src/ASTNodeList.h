#ifndef VUC_AST_NODE_LIST_H
#define VUC_AST_NODE_LIST_H
#include <cstddef>
#ifdef REVCL_VUC_NATIVE_ABI
#include <new>
#endif
template <class T> struct ASTNodeList
{
#ifndef REVCL_VUC_NATIVE_ABI
    static void *operator new(std::size_t n) { return ::operator new[](n); }
#endif
    int length, capacity;
    T *entries;
    T &operator[](int i)
    {
        return entries[i];
    }
    const T &operator[](int i) const
    {
        return entries[i];
    }
    T &At(int i) { return entries[i]; }
    const T &At(int i) const { return entries[i]; }
    int Length() const { return length; }
    int Size() const
    {
        return length;
    }
#ifdef REVCL_VUC_NATIVE_ABI
    ~ASTNodeList() { Release(); }
private:
    static void Destroy(T *buffer, int count)
    {
        while (count > 0) buffer[--count].~T();
        ::operator delete(buffer);
    }
    void Release()
    {
        Destroy(entries, length);
        entries = 0;
        length = capacity = 0;
    }
public:
#endif
    void Resize(int expanded)
    {
        Resize(expanded, entries, length);
    }
    void Resize(int expanded, T *old, int n)
    {
#ifdef REVCL_VUC_NATIVE_ABI
        // Only live elements are constructed: Register has no default ctor.
        T *replacement = static_cast<T *>(::operator new(expanded * sizeof(T)));
        int copied = 0;
        try {
            for (; copied < n; ++copied)
                new (replacement + copied) T(old[copied]);
        } catch (...) {
            Destroy(replacement, copied);
            throw;
        }
        Destroy(entries, length);
        entries = replacement;
#else
        entries = reinterpret_cast<T *>(new char[expanded * sizeof(T)]);
        if (old)
            __builtin_memcpy(entries, old, n * sizeof(T));
#endif
        capacity = expanded;
        length = n;
    }
    void ResizeFromList(int cap, const ASTNodeList &src) __attribute__((always_inline));
    void Append(const T &x) __attribute__((always_inline));
    void Add(const T &item)
    {
#ifdef REVCL_VUC_NATIVE_ABI
        // The input can refer to an element of this list.
        T copy(item);
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        new (entries + length) T(copy);
        ++length;
#else
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = item;
#endif
    }
    ASTNodeList &operator+=(const ASTNodeList &o)
    {
#ifdef REVCL_VUC_NATIVE_ABI
        const int count = o.length;
        for (int i = 0; i < count; ++i)
#else
        for (int i = 0; i < o.length; ++i)
#endif
            Add(o.entries[i]);
        return *this;
    }
    ASTNodeList &operator=(const ASTNodeList &other)
    {
#ifdef REVCL_VUC_NATIVE_ABI
        if (this == &other) return *this;
        if (!other.capacity) {
            Release();
            return *this;
        }
#endif
        if (other.capacity)
            Resize(other.capacity, other.entries, other.length);
        return *this;
    }
    ASTNodeList() : length(0), capacity(0), entries(0)
    {
    }
    ASTNodeList(const ASTNodeList &other)
    {
        capacity = 0;
        entries = 0;
        length = 0;
        if (other.capacity)
            Resize(other.capacity, other.entries, other.length);
    }
    ASTNodeList(const ASTNodeList &other, bool copyFromParser) __attribute__((always_inline));
};
template <class T> inline void ASTNodeList<T>::ResizeFromList(int cap, const ASTNodeList &src)
{
#ifdef REVCL_VUC_NATIVE_ABI
    Resize(cap, src.entries, src.length);
#else
    T *old = src.entries;
    int n = src.length;
    entries = static_cast<T *>(::operator new[](cap * sizeof(T)));
    if (old)
        __builtin_memcpy(entries, old, n * sizeof(T));
    capacity = cap;
    length = n;
#endif
}
template <class T> inline void ASTNodeList<T>::Append(const T &x)
{
#ifdef REVCL_VUC_NATIVE_ABI
    Add(x);
#else
    if (length >= capacity)
        ResizeFromList(capacity ? capacity * 2 : 16, *this);
    entries[length++] = x;
#endif
}
template <class T> inline ASTNodeList<T>::ASTNodeList(const ASTNodeList &other, bool copyFromParser)
    {
        (void)copyFromParser;
        capacity = 0;
        entries = 0;
        length = 0;
        if (other.capacity)
            ResizeFromList(other.capacity, other);
    }
#endif
