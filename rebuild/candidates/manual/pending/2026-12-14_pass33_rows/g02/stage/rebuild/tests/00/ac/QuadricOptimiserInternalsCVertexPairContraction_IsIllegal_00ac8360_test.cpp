#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION_ISILLEGAL
#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32
#include "engine/QuadricOptimiserTypes.h"
// Use the shared STLport allocator, insertion and erase routines. The shared
// rebalance declaration needs a fixture to preserve the iterator sentinel.
namespace std {
typedef _Rb_tree_node_base NodeBase;
#ifndef FABLE_TEST_WITH_QUADRIC_OWNERS
static void promoteChild(NodeBase* parent, NodeBase*& root, bool right)
{
    NodeBase* child = right ? parent->_M_right : parent->_M_left;
    NodeBase* inner = right ? child->_M_left : child->_M_right;
    if (right) { parent->_M_right = inner; child->_M_left = parent; }
    else { parent->_M_left = inner; child->_M_right = parent; }
    if (inner) inner->_M_parent = parent;
    child->_M_parent = parent->_M_parent;
    if (root == parent) root = child;
    else if (parent == child->_M_parent->_M_left) child->_M_parent->_M_left = child;
    else child->_M_parent->_M_right = child;
    parent->_M_parent = child;
}
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(NodeBase* n, NodeBase*& root)
{
    n->_M_color = false;
    while (n != root && !n->_M_parent->_M_color) {
        NodeBase* parent = n->_M_parent;
        NodeBase* top = parent->_M_parent;
        bool right = parent == top->_M_right;
        NodeBase* uncle = right ? top->_M_left : top->_M_right;
        if (uncle && !uncle->_M_color) {
            parent->_M_color = uncle->_M_color = true;
            top->_M_color = false;
            n = top;
        } else {
            if (right != (n == parent->_M_right)) {
                promoteChild(parent,root,!right);
                parent = n;
            }
            parent->_M_color = true;
            top->_M_color = false;
            promoteChild(top,root,right);
            break;
        }
    }
    root->_M_color = true;
}
#endif
typedef _Rb_tree<unsigned long,unsigned long,_Identity<unsigned long>,less<unsigned long>,allocator<unsigned long> > IndexTree;
template IndexTree::iterator IndexTree::_M_insert(NodeBase*,NodeBase*,const unsigned long&,NodeBase*);
template void IndexTree::_M_erase(_Rb_tree_node<unsigned long>*);
}

#ifndef FABLE_TEST_WITH_QUADRIC_OWNERS
// Collapse identical ordered pairs before checking for reused vertices.
inline void QuadricOptimiserInternals::CVertexPairContraction::CleanUp()
{
    unsigned i=0;
    while (i<SubContractions.size()) {
        unsigned previous=0;
        while (previous<i && (SubContractions[previous].Index1!=SubContractions[i].Index1 ||
               SubContractions[previous].Index2!=SubContractions[i].Index2)) ++previous;
        if (previous==i) ++i;
        else SubContractions.erase(SubContractions.begin()+i);
    }
}
#endif
using namespace QuadricOptimiserInternals;
static unsigned int seed = 0x24a179;
static unsigned int random_word()
{
    seed = seed * 1664525u + 1013904223u;
    return seed;
}
int main()
{
    CVertexPairContraction empty;
    empty.CleanUp();
    assert(empty.SubContractions.empty());
    unsigned long keys[] = {0, 1, 2, 3, 17, 63, 0x80000000UL, 0xffffffffUL};
    unsigned counts[2] = {0, 0};
    unsigned duplicate_pairs = 0;
    for (unsigned t = 0; t < 4096; ++t) {
        CVertexPairContraction contraction;
        CSubContraction unique[20];
        unsigned size = 0;
        unsigned n = t % 21;
        for (unsigned j = 0; j < n; ++j) {
            CSubContraction sub;
            sub.Index1 = (t % 3) ? keys[(random_word() >> 16) % 8] : 2 * j;
            sub.Index2 = (t % 3) ? keys[(random_word() >> 16) % 8] : 2 * j + 1;
            if (j && !(t % 5)) sub = contraction.SubContractions[j - 1];
            contraction.SubContractions.push_back(sub);
            unsigned k = 0;
            while (k < size && (unique[k].Index1 != sub.Index1 || unique[k].Index2 != sub.Index2)) ++k;
            if (k == size) unique[size++] = sub;
            else ++duplicate_pairs;
        }
        unsigned long index[40];
        bool expected = false;
        for (unsigned k = 0; k < size; ++k) {
            index[2 * k] = unique[k].Index1;
            index[2 * k + 1] = unique[k].Index2;
        }
        for (unsigned i = 0; i < 2 * size; ++i)
            for (unsigned j = 0; j < i; ++j)
                if (index[i] == index[j]) expected = true;
        contraction.Weight2 = 19.5f;
        contraction.Cost = -0.5f;
        const bool actual = contraction.IsIllegal();
        assert(actual == expected && contraction.SubContractions.size() == size);
        assert(contraction.Weight2 == 19.5f && contraction.Cost == -0.5f);
        for (unsigned i = 0; i < size; ++i) {
            assert(contraction.SubContractions[i].Index1 == unique[i].Index1);
            assert(contraction.SubContractions[i].Index2 == unique[i].Index2);
        }
        ++counts[actual];
    }
    assert(duplicate_pairs && counts[0] > 512 && counts[1] > 512);
    puts("4096 cases");
    puts("00ac8360_TEST PASS");
    return 0;
}
