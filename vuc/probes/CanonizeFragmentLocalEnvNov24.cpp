// Original-length reconstruction, 222/224 verified instruction bytes.
#include "../src/MLGameString.h"
#include "../src/MLHashFunGameString.h"
template<class K,class V,class H,int N> struct MLHashTable {
    struct Node {
        K key; unsigned hash; V value; Node *next;
        Node(const K &k,unsigned h,const V &v):key(k),hash(h),value(v) {}
    };
    Node *heads[N];
    void clear();
};
namespace IR {
struct Stmt_Data;
struct Fragment_Data { virtual void zzzzMakeRTTIWork(); int kind; };
struct FragConstant_Data : Fragment_Data { MLGameString name,output; };
struct FragFunction_Data : Fragment_Data { MLGameString name; int unknown[3]; Stmt_Data *stmt; };
}
typedef MLHashTable<MLGameString,MLGameString,MLHashFun<MLGameString>,513> Env;
extern Env globalEnv,localEnv;
void Canonize_Reduce(IR::Stmt_Data *);
void Canonize_Reduce(IR::Fragment_Data *fragment)
{
    if (fragment->kind == 2) {
        IR::FragFunction_Data *f=static_cast<IR::FragFunction_Data *>(fragment);
        if (f->stmt) {
            localEnv.clear();
            Canonize_Reduce(f->stmt);
        }
    } else if (fragment->kind == 1) {
        IR::FragConstant_Data *f=static_cast<IR::FragConstant_Data *>(fragment);
        const MLGameString &name=f->name;
        const MLGameString &value=f->output;
        Env::Node *node=new Env::Node(name,MLHashFun<MLGameString>().Hash(name),value);
        unsigned index=node->hash%513;
        node->next=globalEnv.heads[index];
        globalEnv.heads[index]=node;
    }
}
