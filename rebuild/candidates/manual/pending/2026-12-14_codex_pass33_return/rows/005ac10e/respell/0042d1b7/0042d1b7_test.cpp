#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
namespace NUISystem {class CComponent{};}
namespace std {
template<class K,class V>struct pair {K first;V second;};
template<class T>struct less {};template<class T>class allocator{};
template<class K,class V,class C=less<K>,class A=allocator<pair<K const,V> > >class map {
public: void* header;unsigned count;C cmp;V& operator[](K const&);
};}
struct Node {unsigned colour;Node* parent;Node* left;Node* right;void* key;long value;};
static void release(Node* n){while(n){Node* next=n->left;release(n->right);free(n);n=next;}}
int main(){
 NUISystem::CComponent objects[8];
 for(unsigned s=0;s<8192;++s){
    Node end={0};end.left=end.right=&end;
    std::map<NUISystem::CComponent*,long> m;m.header=&end;m.count=0;
    unsigned count=1+s%8,increment=1+2*((s>>3)%4);
    for(unsigned i=0;i<count;++i){
     unsigned j=((s>>5)+i*increment)&7;NUISystem::CComponent* key=objects+j;long& value=m[key];
     assert(value==0 && m.count==i+1);value=(long)s*9+(long)j-30;
    }
    for(i=0;i<count;++i){unsigned j=((s>>5)+i*increment)&7;assert(m[objects+j]==(long)s*9+(long)j-30 && m.count==count);}
    assert(end.parent&&end.parent->parent==&end);release(end.parent);
 }
 puts("0042d1b7_TEST PASS 8192 retail map lookups, insertion orders and mutable values");
}
