#ifndef VUC_COMPILATION_STORAGE_H
#define VUC_COMPILATION_STORAGE_H

// The original compiler retains its AST and intermediate graph until exit.
// Native builds explicitly own these objects for one compilation, including
// abandoned parser reductions and intermediate expressions replaced by rewrites.
#ifdef REVCL_VUC_NATIVE_ABI
#include <vector>
#include <cassert>

class CompilationStorage
{
    struct Allocation
    {
        void *object;
        void (*destroy)(void *);
        Allocation(void *value, void (*destructor)(void *)) : object(value), destroy(destructor)
        {
        }
    };
    std::vector<Allocation> allocations;
    static CompilationStorage *active;
    CompilationStorage(const CompilationStorage &);
    CompilationStorage &operator=(const CompilationStorage &);

    template <class T> static void Destroy(void *object)
    {
        delete static_cast<T *>(object);
    }
    template <class T> static void DestroyArena(void *object)
    {
        static_cast<T *>(object)->~T();
    }

    template <class T> static T *Adopt(T *object, void (*destroy)(void *))
    {
        assert(active);
        try
        {
            active->allocations.push_back(Allocation(object, destroy));
        }
        catch (...)
        {
            destroy(object);
            throw;
        }
        return object;
    }

  public:
    CompilationStorage();
    ~CompilationStorage();
    template <class T> static T *Own(T *object)
    {
        return Adopt(object, &Destroy<T>);
    }
    template <class T> static T *OwnArena(T *object)
    {
        return Adopt(object, &DestroyArena<T>);
    }
};

#define VUC_OWN(expression) CompilationStorage::Own(expression)
#define VUC_OWN_AST(expression) CompilationStorage::OwnArena(expression)
#else
// Preserve the original expression and its constructor argument contracts.
#define VUC_OWN(expression) expression
#define VUC_OWN_AST(expression) expression
#endif
#endif
