#include <cstring>
#include <cstdio>
#include <cassert>
#include <cstdarg>
#include <new>

class MLTempString;

template <class T> struct MLHashFun;
template <> struct MLHashFun<const char *> {
    unsigned Hash(const char *const &value);
    bool IsEqual(const char *const &lhs, const char *const &rhs);
};

struct MLGameStringData {
    unsigned hash;
    const char *text;
    unsigned length;
    bool temporary;
    MLGameStringData(const char *value, bool is_temporary);
};

class MLGameString {
public:
    MLGameString();
    MLGameString(const char *text, bool temporary = false);
    MLGameString(const MLGameString &other);
    MLGameString(const MLTempString &temporary);
    const char *c_str() const;
    bool operator==(const MLGameString &other) const { return data_ == other.data_; }
    MLGameStringData *data_;
};

template <> struct MLHashFun<MLGameString> {
    unsigned Hash(const MLGameString &key);
    bool IsEqual(const MLGameString &lhs, const MLGameString &rhs);
};

template <class Key, class Value, class Hasher, int Buckets>
class MLHashTable {
public:
    struct Node {
        Key key;
        unsigned hash;
        Value value;
        Node *next;
        Node(const Key &k, const Value &v) {
            hash = Hasher().Hash(k);
            key = k;
            value = v;
        }
    };
    MLHashTable() {
        for (int i = 0; i < Buckets; ++i)
            heads[i] = 0;
    }
    ~MLHashTable() { clear(); }
    void clear() throw() {
        for (int index = 0; index < Buckets; ++index) {
            while (heads[index]) {
                Node *node = heads[index];
                heads[index] = node->next;
                ::operator delete(node);
            }
        }
    }
    Value FindCopy(const Key &key) {
        unsigned hash = Hasher().Hash(key);
        Node *node = heads[hash % Buckets];
        while (node) {
            if (node->hash == hash && Hasher().IsEqual(node->key, key))
                return node->value;
            node = node->next;
        }
        return Value();
    }
protected:
    Node *heads[Buckets];
};

class MLGameStringTable :
    public MLHashTable<const char *, MLGameStringData *,
                       MLHashFun<const char *>, 513> {
public:
    static MLGameStringTable *Get();
    MLGameStringData *Add(const char *text, bool temporary);
    MLGameStringTable() : count_(0), used_(0) {}
private:
    unsigned count_;
    unsigned used_;
};

class MLTempStringData {
public:
    static MLTempStringData *Get();
    MLTempStringData() {
        memset(bytes_, 'X', sizeof bytes_);
        bytes_[0x1fbf] = 0;
        used_ = 0;
    }
    char *FormatString(const char *format, ...);
    int Max() const { return 0x1fbf; }
    char *Reserve(int length);
    char *VFormatString(const char *format, char *arguments);
private:
    char bytes_[0x2fc0];
    unsigned used_;
};

class MLTempString {
public:
    const char *text;
    MLTempString(const char *format, ...);
    MLTempString();
    MLTempString *Set(const char *format, ...);
    MLTempString &operator+=(const MLTempString &other);
    MLTempString operator+(const MLTempString &other);
};

MLGameStringData::MLGameStringData(const char *value, bool is_temporary)
{
    temporary = is_temporary;
    length = strlen(value);
    MLHashFun<const char *> hasher;
    hash = hasher.Hash(value);
    if (is_temporary)
        text = value;
    else {
        char *copy = new char[length + 1];
        strcpy(copy, value);
        text = copy;
    }
}

MLGameString::MLGameString() : data_(0) {}

MLGameString::MLGameString(const char *text, bool temporary)
    : data_(MLGameStringTable::Get()->Add(text, temporary)) {}

MLGameString::MLGameString(const MLGameString &other) : data_(other.data_) {}

MLGameString::MLGameString(const MLTempString &temporary)
{
    const char *text = temporary.text;
    data_ = MLGameStringTable::Get()->Add(text, false);
}

const char *MLGameString::c_str() const
{
    return data_->text;
}

MLGameStringTable *MLGameStringTable::Get()
{
    static MLGameStringTable gst;
    return &gst;
}

MLGameStringData *MLGameStringTable::Add(const char *text, bool temporary)
{
    MLGameStringData *found = FindCopy(text);
    if (found) return found;
    MLGameStringData *data = new MLGameStringData(text, temporary);
    typedef MLHashTable<const char *, MLGameStringData *,
                        MLHashFun<const char *>, 513> Table;
    const char *const &name = data->text;
    Table::Node *node = new Table::Node(name, data);
    unsigned index = node->hash % 513;
    node->next = heads[index];
    heads[index] = node;
    return data;
}

unsigned MLHashFun<MLGameString>::Hash(const MLGameString &key)
{
    return key.data_ ? key.data_->hash : 0;
}

bool MLHashFun<MLGameString>::IsEqual(const MLGameString &lhs,
                                      const MLGameString &rhs)
{
    return lhs == rhs;
}

MLTempStringData *MLTempStringData::Get()
{
    static MLTempStringData tsd;
    return &tsd;
}

char *MLTempStringData::FormatString(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    char *result = VFormatString(format,
#ifdef REVCL_VUC_NATIVE_ABI
        reinterpret_cast<char *>(&arguments)
#else
        (char *)arguments
#endif
    );
    va_end(arguments);
    return result;
}

inline char *MLTempStringData::Reserve(int strLen)
{
    if (Max() - (int)used_ < strLen) {
        used_ = 0;
#line 145 "../megalib/MLGameString.cpp"
        assert(Max() > strLen);
    }
    return bytes_ + used_;
}

char *MLTempStringData::VFormatString(const char *format, char *arguments)
{
#ifdef REVCL_VUC_NATIVE_ABI
    va_list &args = *reinterpret_cast<va_list *>(arguments);
    va_list copy;
    va_copy(copy, args);
    int length = vsnprintf(0, 0, format, copy);
    va_end(copy);
    if (length < 0 || length >= Max())
        throw std::bad_alloc();
    char *start = Reserve(length + 1);
    va_copy(copy, args);
    vsnprintf(start, length + 1, format, copy);
    va_end(copy);
    used_ += length + 1;
    return start;
#else
    int strLen = strlen(format);
    char *start = Reserve(strLen + 1);
    int numWritten = vsprintf(start, format, (va_list)arguments);
    if (numWritten < 0) {
        used_ = 0;
        start = bytes_;
        numWritten = vsprintf(start, format, (va_list)arguments);
#line 200 "../megalib/MLGameString.cpp"
        assert(numWritten >= 0);
    }
    used_ += numWritten + 1;
    return start;
#endif
}

MLTempString::MLTempString(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    text = MLTempStringData::Get()->VFormatString(format,
#ifdef REVCL_VUC_NATIVE_ABI
        reinterpret_cast<char *>(&arguments)
#else
        (char *)arguments
#endif
    );
    va_end(arguments);
}

MLTempString::MLTempString()
{
    text = MLTempStringData::Get()->FormatString("");
}

MLTempString *MLTempString::Set(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    text = MLTempStringData::Get()->VFormatString(format,
#ifdef REVCL_VUC_NATIVE_ABI
        reinterpret_cast<char *>(&arguments)
#else
        (char *)arguments
#endif
    );
    va_end(arguments);
    return this;
}

MLTempString &MLTempString::operator+=(const MLTempString &other)
{
    const char *second = other.text;
    const char *first = text;
    Set("%s%s", first, second);
    return *this;
}

MLTempString MLTempString::operator+(const MLTempString &other)
{
    const char *second = other.text;
    const char *first = text;
    return MLTempString("%s%s", first, second);
}
