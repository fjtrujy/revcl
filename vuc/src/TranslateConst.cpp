// Reconstructed VUC TranslateConst at 0x0806bdd0.
// The original ELF calls __strtod_internal(s, 0, 0), not out-of-line strtod.
#include "MLGameString.h"
#include <cstdlib>
#if defined(__GNUC__) && __GNUC__ == 3 && defined(__linux__)
extern "C" double __strtod_internal(const char*,char**,int);
#endif
struct Type { unsigned kind, component, width, properties; };
namespace IR {
struct Data { virtual void virtualMethod(); unsigned kind; explicit Data(unsigned type): kind(type) {} };
struct ConstLit_Data : Data {
    MLGameString source; virtual void virtualMethod();
    explicit ConstLit_Data(const MLGameString &value):Data(7),source(value) {}
};
}
IR::Data *TranslateConst(const MLGameString &value,const Type &type)
{
    MLGameString text("", false);
    switch(type.kind) {
    case 2: {
        text = MLGameString(value == MLGameString("true",false) ? "1" : "0",false);
        break;
    }
    case 3: {
#if defined(__GNUC__) && __GNUC__ == 3 && defined(__linux__)
        float scalar = (float)__strtod_internal(value.c_str(),0,0);
#else
        float scalar = (float)std::strtod(value.c_str(),0);
#endif
        text=MLGameString(MLTempString("%e",(double)scalar));
        break;
    }
    default:
        text = value;
        break;
    }
    return new IR::ConstLit_Data(text);
}
