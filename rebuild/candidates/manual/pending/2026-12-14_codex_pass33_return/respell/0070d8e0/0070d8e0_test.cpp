#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#ifndef TEST_NATIVE_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE
#else
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#endif
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_REMOVE_PREDICATES_PASS33
#include "engine/CAnimateThing.h"

typedef std::_List_node<CAnimSet> Node;
typedef std::_List_node_base Base;
#ifndef TEST_NATIVE_LIST
template void std::list<CAnimSet>::remove_if(CPointersEquivalent<const CAnimSet>);
#endif

struct Queue {
    Base anchor;
    CAnimSet* members[9];
    unsigned types[9];
    unsigned size;
    void fill(unsigned char* slot,unsigned seed) {
        Base* p=&anchor;
        memcpy(slot,&p,sizeof p);
        anchor._M_next=anchor._M_prev=&anchor;
        size=seed%10;
        for(unsigned j=0;j<size;++j) {
            Node* node=static_cast<Node*>(calloc(1,sizeof(Node)));
            node->_M_prev=anchor._M_prev; node->_M_next=&anchor;
            anchor._M_prev->_M_next=node; anchor._M_prev=node;
            members[j]=&node->_M_data;
            types[j]=(seed+j*3)%6;
            reinterpret_cast<unsigned char*>(members[j])[0x50]=(unsigned char)types[j];
        }
    }
    bool verify(long type,const CAnimSet* target) {
        Base* prev=&anchor;
        for(unsigned j=0;j<size;++j) {
            if (members[j]==target) continue;
            Base* pos=prev->_M_next;
            if(pos==&anchor || pos->_M_prev!=prev || &static_cast<Node*>(pos)->_M_data!=members[j]) return false;
            prev=pos;
        }
        if(prev->_M_next!=&anchor || anchor._M_prev!=prev) return false;
        Base* node=anchor._M_next;
        while(node!=&anchor) {
            Base* next=node->_M_next;
            free(node);
            node=next;
        }
        return true;
    }
};

int main()
{
    union { double align; unsigned char bytes[sizeof(CAnimateThing)]; } image;
    for(unsigned seed=0;seed<4096;++seed) {
        memset(&image,0,sizeof image);
        CAnimateThing* owner=reinterpret_cast<CAnimateThing*>(image.bytes);
        Queue now,later;
        now.fill(image.bytes+0x58,seed);
        later.fill(image.bytes+0x64,seed/10);
        long type=(long)((seed/100)%8)-1;
        Queue& chosen=(seed&1)?now:later;
        unsigned index=(seed/100)%10;
        const CAnimSet* target=index<chosen.size?chosen.members[index]:0;
        owner->RemoveCombinationAnim(target);
        if(!now.verify(type,target) || !later.verify(type,target)) return 1;
    }
    puts("0070d8e0_TEST PASS 4096 pairs of animation queues");
    return 0;
}
