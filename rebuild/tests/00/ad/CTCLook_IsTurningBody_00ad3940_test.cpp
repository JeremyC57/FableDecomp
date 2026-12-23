// Behaviour test for 0x00AD3940 QuadricOptimiserInternals::CIndexList::AddIndex(unsigned long index)
// Links with the row's object: the list's set is the tree the insert is called on, the index goes through by address, and the returned pair is dropped.
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include <new>
#include "stlport/fable_map.h"

namespace QuadricOptimiserInternals {
class CIndexList { public: void AddIndex(unsigned long index); void* Header; unsigned int Count; int Compare; };
}
typedef std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> > TULongTree;
static void* g_this = 0;
static unsigned long g_value = 0;
static int g_calls = 0;
namespace std {
template <> pair<TULongTree::iterator, bool> TULongTree::insert_unique(const unsigned long& value)   // 0x00514C10
{
    g_this = this;
    g_value = value;
    ++g_calls;
    pair<TULongTree::iterator, bool> r;
    r.second = true;
    return r;
}
}
typedef void (QuadricOptimiserInternals::CIndexList::*TAddIndex)(unsigned long);
namespace QuadricOptimiserInternals { TAddIndex IndexListAddIndexAddress(); }

int main()
{
    QuadricOptimiserInternals::CIndexList list;
    list.Header = 0;
    list.Count = 7;
    list.Compare = 0;
    (list.*QuadricOptimiserInternals::IndexListAddIndexAddress())(0x1234);
    if (g_calls != 1 || g_this != &list || g_value != 0x1234 || list.Count != 7) { printf("FAIL\n"); return 1; }
    printf("OK_TURN\n");
    return 0;
}
