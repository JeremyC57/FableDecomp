#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#ifdef _MSC_VER
typedef unsigned __int64 MapKey;
#else
typedef unsigned long long MapKey;
#endif
typedef std::_Rb_tree_base<MapKey,std::allocator<MapKey> > TreeBase;
namespace std {
template<> _Rb_tree_base<MapKey,allocator<MapKey> >::~_Rb_tree_base();
}
struct TestTree : TreeBase {
    TestTree() : TreeBase(std::allocator<MapKey>()) {}
    void* header() { return _M_header._M_data; }
    void detach() { _M_header._M_data=0; }
};
int main()
{
    for (int i=0;i<4096;++i) {
        TestTree tree;
        if (!tree.header()) return 1;
        if (i&1) {
            void* original = tree.header();
            tree.detach();
            free(original);
        }
    }
    puts("00825f10_TEST PASS");
    return 0;
}
