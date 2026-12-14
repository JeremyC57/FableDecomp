#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include <assert.h>
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "fable_compiler.h"
#include "stlport/fable_map.h"
typedef std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> > Tree;
struct Probe : Tree {
    Probe() : Tree(std::less<unsigned long>(),std::allocator<unsigned long>()) {}
    void verify() {
        std::_Rb_tree_node<unsigned long>* h=_M_header._M_data;
        assert(h && !h->_M_color && !h->_M_parent && h->_M_left==h && h->_M_right==h && size()==0);
    }
    void fill(unsigned count) {
        typedef std::_Rb_tree_node<unsigned long> Node;
        Node* h=_M_header._M_data;
        Node* previous=h;
        for (unsigned i=0;i<count;++i) {
            Node* n=_M_header.allocate(1);
            n->_M_color=true;
            n->_M_value_field=i;
            n->_M_parent=previous;
            n->_M_left=n->_M_right=0;
            if (i) previous->_M_right=n;
            else h->_M_parent=h->_M_left=n;
            h->_M_right=n; previous=n;
            ++_M_node_count;
        }
    }
};
int main() {
    for(int i=0;i<8192;++i) {
        Probe tree;
        tree.verify();
        tree.fill(i%32);
        assert(tree.size()==unsigned(i%32));
        tree.clear();
        tree.verify();
        tree.clear();
        tree.verify();
    }
    puts("004cff70_TEST PASS 8192 cases");
    return 0;
}
