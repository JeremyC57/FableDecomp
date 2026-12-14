#define TEST_GROUP
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <new>
namespace NUISystem { class CComponent;class CList; }
namespace std {
template<class T> class allocator {};
template<class K,class V>struct pair {K first;V second;};
template<class T>struct less {};
template<class T>struct _Select1st {};
template<class K,class V,class Selector,class Compare,class Alloc>class _Rb_tree {
public:
    void* header;
    unsigned count;
    Compare comparator;
    void clear();
    ~_Rb_tree();
};
}
typedef NUISystem::CComponent* Key;
typedef std::pair<Key const,std::pair<long,long> > TradeEntry;
typedef std::_Rb_tree<Key,TradeEntry,std::_Select1st<TradeEntry>,
                       std::less<Key>,std::allocator<TradeEntry> > Tree;
struct Node {unsigned colour;Node* parent;Node* left;Node* right;unsigned data[3];};
#ifndef TEST_GROUP
static Tree* expected;
static unsigned calls;
namespace std {
template<> inline void Tree::clear() {
    assert(this==expected);
    ++calls;
    count=0;
}
}
#else
static Node* make(Node* parent,unsigned n) {
    if(!n) return 0;
    Node* node=(Node*)malloc(sizeof(Node));
    assert(node);
    node->parent=parent;
    node->left=make(node,(n-1)/2);
    node->right=make(node,n/2);
    return node;
}
#endif
static void testPairs() {
    assert(sizeof(Tree)==12);
    for(unsigned i=0;i<8192;++i) {
        unsigned storage[5]={987,0,0,0,654};
        Tree* tree=new(storage+1) Tree;
        tree->count=i%32;
        Node* header=(Node*)malloc(sizeof(Node));
        assert(header);
        tree->header=header;
#ifdef TEST_GROUP
        header->parent=make(header,tree->count);
        header->left=header->right=header;
#else
        Tree dummy;
        expected=&dummy;
        dummy.header=0;dummy.count=0;
        dummy.clear();
        calls=0;expected=tree;
        if(i&1) {free(header);tree->header=0;}
#endif
        tree->~Tree();
        assert(storage[0]==987 && storage[2]==0 && storage[4]==654);
#ifndef TEST_GROUP
        assert(calls==1);
        expected=&dummy;
#endif
    }

}
typedef std::pair<Key const,NUISystem::CList* > ListTradeEntry;
typedef std::_Rb_tree<Key,ListTradeEntry,std::_Select1st<ListTradeEntry>,
                       std::less<Key>,std::allocator<ListTradeEntry> > ListTree;
int main() {
    testPairs();
    assert(sizeof(ListTree)==12);
    for(unsigned i=0;i<8192;++i) {
        unsigned storage[5]={987,0,0,0,654};
        ListTree* tree=new(storage+1) ListTree;
        tree->count=i%32;
        Node* header=(Node*)malloc(sizeof(Node));
        assert(header);
        tree->header=header;
#ifdef TEST_GROUP
        header->parent=make(header,tree->count);
        header->left=header->right=header;
#else
        ListTree dummy;
        expected=&dummy;
        dummy.header=0;dummy.count=0;
        dummy.clear();
        calls=0;expected=tree;
        if(i&1) {free(header);tree->header=0;}
#endif
        tree->~ListTree();
        assert(storage[0]==987 && storage[2]==0 && storage[4]==654);
#ifndef TEST_GROUP
        assert(calls==1);
        expected=&dummy;
#endif
    }
    puts("005b211f_GROUP PASS 8192");
}
