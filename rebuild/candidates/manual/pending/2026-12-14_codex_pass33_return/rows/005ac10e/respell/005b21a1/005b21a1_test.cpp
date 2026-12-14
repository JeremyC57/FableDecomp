#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
namespace NUISystem { class CComponent;class CList; }
class CWideString {protected:static long NoStrings; public:void* storage;static long& LiveCount(){return NoStrings;}};
long CWideString::NoStrings=0;
namespace std {
template<class T> class allocator {};
template<class K,class V>struct pair {K first;V second;pair():first(),second(){} };
template<class T>struct less {};
template<class T>struct _Select1st {};
template<class V>struct _Rb_tree_node { unsigned colour;_Rb_tree_node* parent;_Rb_tree_node* left;_Rb_tree_node* right;V value;};
template<class K,class V,class Selector,class Compare,class Alloc>class _Rb_tree {
private:
    void _M_erase(_Rb_tree_node<V>*);
public:
    _Rb_tree_node<V>* header;unsigned count;Compare comparator;void clear();void eraseFixtureNode(_Rb_tree_node<V>* p){_M_erase(p);}
};
}
typedef NUISystem::CComponent* Key;
typedef std::pair<Key const,std::pair<CWideString,long> > Entry;
typedef std::_Rb_tree_node<Entry> Node;
typedef std::_Rb_tree<Key,Entry,std::_Select1st<Entry>,std::less<Key>,std::allocator<Entry> > RetailTree;
typedef RetailTree TestTree;
int main(){
    TestTree tree;
    for(unsigned seed=0;seed<8192;++seed){
        Node empty={0};Node* nodes[7]={0};tree.header=&empty;tree.count=seed%8;
        for(unsigned i=0;i<tree.count;++i){
            nodes[i]=(Node*)calloc(1,sizeof(Node));assert(nodes[i]);
            if(i){Node* parent=nodes[(i-1)/2];nodes[i]->parent=parent;
                if(i&1)parent->left=nodes[i];else parent->right=nodes[i];}
        }
        empty.parent=nodes[0];empty.left=tree.count?nodes[tree.count-1]:&empty;empty.right=tree.count?nodes[0]:&empty;
        CWideString::LiveCount()=tree.count;tree.clear();assert(tree.count==0&&!empty.parent&&empty.left==&empty&&empty.right==&empty);assert(CWideString::LiveCount()==0);
    }
    puts("005b21a1_TEST PASS 8192 populated and empty retail component trees");
}
