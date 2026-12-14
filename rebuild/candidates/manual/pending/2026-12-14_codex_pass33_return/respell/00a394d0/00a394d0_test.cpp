#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include <assert.h>
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_SPEECH_CTOR_DECL26
#include "fable_compiler.h"
#include "stlport/fable_map.h"
typedef std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> > Tree;
struct Probe : Tree {
    Probe() : Tree(std::less<unsigned long>(),std::allocator<unsigned long>()) {}
    void verify() {
        std::_Rb_tree_node<unsigned long>* h=_M_header._M_data;
        assert(h && !h->_M_color && !h->_M_parent && h->_M_left==h && h->_M_right==h && size()==0);
    }
};
int main() {
    for(int i=0;i<8192;++i) {
        Probe tree;
        tree.verify();
    }
    puts("00a394d0_TEST PASS 8192 cases");
    return 0;
}
