#ifndef VUC_AST_NODE_LIST_H
#define VUC_AST_NODE_LIST_H
#include <cstddef>
template <class T> struct ASTNodeList
{
    static void *operator new(std::size_t n) { return ::operator new[](n); }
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
    void Resize(int expanded)
    {
        Resize(expanded, entries, length);
    }
    void Resize(int expanded, T *old, int n)
    {
        entries = reinterpret_cast<T *>(new char[expanded * sizeof(T)]);
        if (old)
            __builtin_memcpy(entries, old, n * sizeof(T));
        capacity = expanded;
        length = n;
    }
    void ResizeFromList(int cap, const ASTNodeList &src) __attribute__((always_inline));
    void Append(const T &x) __attribute__((always_inline));
    void Add(const T &item)
    {
        if (length >= capacity)
            Resize(capacity ? 2 * capacity : 16);
        entries[length++] = item;
    }
    ASTNodeList &operator+=(const ASTNodeList &o)
    {
        for (int i = 0; i < o.length; ++i)
            Add(o.entries[i]);
        return *this;
    }
    ASTNodeList &operator=(const ASTNodeList &other)
    {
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
    T *old = src.entries;
    int n = src.length;
    entries = static_cast<T *>(::operator new[](cap * sizeof(T)));
    if (old)
        __builtin_memcpy(entries, old, n * sizeof(T));
    capacity = cap;
    length = n;
}
template <class T> inline void ASTNodeList<T>::Append(const T &x)
{
    if (length >= capacity)
        ResizeFromList(capacity ? capacity * 2 : 16, *this);
    entries[length++] = x;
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
