#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
namespace NUISystem { class CComponent {public:long key;}; }
struct Link {Link* next;Link* previous;NUISystem::CComponent* data;};
namespace std {
template<class T>class allocator {};
template<class T,class Alloc=allocator<T> >class list {
public:
    Link* root;
    list(Link* r) : root(r) {}
    list(const list&);
};
}
typedef std::list<NUISystem::CComponent*> Items;
int main(){
    NUISystem::CComponent keys[16];
    for(unsigned seed=0;seed<8192;++seed) {
        Link nodes[17];unsigned count=seed%17;
        for(unsigned i=0;i<=count;++i) {
            nodes[i].next=i==count?nodes:nodes+i+1;
            nodes[i].previous=i?nodes+i-1:nodes+count;
            if (i) nodes[i].data=(seed+i)%7?keys+((seed+i)%16):0;
        }
        Items source(nodes),copy(source);
        assert(source.root==nodes && copy.root!=nodes);
        Link* cursor=copy.root->next;
        for(i=1;i<=count;++i){
            assert(cursor && cursor!=copy.root && cursor!=nodes+i);
            assert(cursor->data==nodes[i].data && cursor->previous->next==cursor && cursor->next->previous==cursor);
            cursor=cursor->next;
        }
        assert(cursor==copy.root && cursor->next->previous==cursor && cursor->previous->next==cursor);
        cursor=copy.root->next;
        while(cursor!=copy.root){Link* next=cursor->next;free(cursor);cursor=next;}
        free(copy.root);
    }
    puts("0042bf06_TEST PASS 8192 distinct component lists, empty lists and null elements");
}
