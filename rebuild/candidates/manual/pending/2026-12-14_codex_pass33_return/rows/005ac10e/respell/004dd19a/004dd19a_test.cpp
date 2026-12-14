#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <new>
namespace NUISystem {class CComponent;}
namespace std {
template<class T>class allocator{};template<class K,class T>struct pair {K first;T second;};
template<class T>struct less{};template<class T>struct _Select1st{};
template<class T>struct _Rb_tree_node {unsigned char colour;char spare[3];_Rb_tree_node* parent;_Rb_tree_node* left;_Rb_tree_node* right;T value;};
template<class V,class A>class _Rb_tree_base {public:_Rb_tree_node<V>* header;_Rb_tree_base(const A&);};
template<class K,class V,class S,class C,class A>class _Rb_tree:public _Rb_tree_base<V,A> {public:unsigned count;C cmp;_Rb_tree(const C&,const A&);~_Rb_tree();};
template<class K,class V,class C=less<K>,class A=allocator<pair<K const,V> > >class map {public:typedef pair<K const,V> Entry;_Rb_tree<K,Entry,_Select1st<Entry>,C,A> tree;map();};
}
typedef NUISystem::CComponent* Key;
typedef std::pair<Key const,long> Entry;
typedef std::_Rb_tree_node<Entry> Node;
typedef std::_Rb_tree_base<Entry,std::allocator<Entry> > Base;
typedef std::_Rb_tree<Key,Entry,std::_Select1st<Entry>,std::less<Key>,std::allocator<Entry> > Tree;
typedef std::map<Key,long> Map;
int main(){for(unsigned j=0;j<8192;++j){
    unsigned storage[8]={0xabababab,0xcdcdcdcd};std::less<Key> cmp; std::allocator<Entry> allocator;
    Tree* tree=new(storage) Tree(cmp,allocator);Node* h=tree->header;assert(h&&tree->count==0&&!h->colour&&!h->parent&&h->left==h&&h->right==h);free(h);
}
puts("004dd19a_TEST PASS 8192 retail component map header lifetimes");}
