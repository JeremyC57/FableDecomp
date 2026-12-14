#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
class CThing;namespace NUISystem {class CComponent;}
namespace std {
template<class A,class B> struct pair {A first;B second;};
template<class V> struct _Nonconst_traits {};
struct _Rb_tree_node_base {bool red;_Rb_tree_node_base* parent;_Rb_tree_node_base* left;_Rb_tree_node_base* right;};
template<class V,class Traits> struct _Rb_tree_iterator { _Rb_tree_node_base* current;_Rb_tree_iterator& operator--();};
}
typedef std::_Rb_tree_node_base Node;
typedef std::pair<CThing* const,NUISystem::CComponent*> Entry;
typedef std::_Rb_tree_iterator<Entry,std::_Nonconst_traits<Entry> > Iter;
int main() {
    for(unsigned sample=0;sample<8192;++sample) {
        Node nodes[32]={0},head={0};unsigned order[32];unsigned count=sample%32+1,seed=sample+17;
        for(unsigned j=0;j<count;++j)order[j]=j;
        for(unsigned i=count-1;i>0;--i) { seed=1664525*seed+1013904223;unsigned j=seed%(i+1),v=order[j];order[j]=order[i];order[i]=v; }
        Node* root=0;
        for(unsigned j=0;j<count;++j) {
            unsigned id=order[j];Node* node=nodes+id;node->red=true;
            Node** place=&root;Node* p=&head;
            while(*place) {p=*place;place=node<p?&p->left:&p->right;}
            node->parent=p;*place=node;
        }
        head.parent=root;head.left=nodes;head.right=nodes+count-1;Iter it={&head};
        for(unsigned i=count;i>0;--i) { assert(&(--it)==&it);assert(it.current==nodes+i-1); }
    }
    puts("006235f0_TEST PASS 8192 tree shapes and predecessor traversal");
}
