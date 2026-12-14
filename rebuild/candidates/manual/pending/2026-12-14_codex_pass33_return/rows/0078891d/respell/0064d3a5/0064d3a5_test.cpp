#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "0064d3a5.cpp"
#else
#define FABLE_RETAIL_TRAP_PERCEIVED_THINGS_PASS32
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#endif
#include "engine/CBaseObjectPointer.h"
typedef std::vector<const CThing*> Things;
struct Node { Node* next; Node* previous; unsigned long vptr; CBaseObjectPointer* record; };
int __cdecl main() {
    unsigned long storage[sizeof(NPlayerGui::CDrawPerceivers)/sizeof(unsigned long)]={0};
    NPlayerGui::CDrawPerceivers* drawer=reinterpret_cast<NPlayerGui::CDrawPerceivers*>(storage);
    unsigned long identities[4]; Node head,nodes[8];
    *reinterpret_cast<Node**>(reinterpret_cast<char*>(drawer)+0x3c)=&head;
    unsigned count=0;
    for(unsigned seed=0;seed<4096;++seed){
        unsigned n=seed%9;Things out;CBaseObjectPointer records[8];CThing* expected[8];bool released[8];
        head.next=n?nodes:&head;head.previous=n?nodes+n-1:&head;
        for(unsigned i=0;i<n;++i){
            unsigned mode=(seed>>(i%6))%4;nodes[i].next=i+1==n?&head:nodes+i+1;
            nodes[i].previous=i?nodes+i-1:&head;released[i]=(mode==3);expected[i]=0;
            records[i].object=0;records[i].refcount=3;
            if(mode==0)nodes[i].record=0;
            else if(mode==3){nodes[i].record=new CBaseObjectPointer;nodes[i].record->refcount=1;nodes[i].record->object=0;}
            else{nodes[i].record=records+i;if(mode==1){expected[i]=reinterpret_cast<CThing*>(identities+(i+seed)%4);records[i].object=expected[i];}}
        }
        drawer->GetPerceivedThings(out);if(out.size()!=n)return 1;
        for(unsigned j=0;j<n;++j){
            if(out[j]!=expected[j])return 1;
            if(expected[j]){if(nodes[j].record!=records+j||records[j].refcount!=3)return 1;}
            else if(nodes[j].record)return 1;
            if(!released[j]&&!expected[j]&&records[j].refcount!=2&&records[j].refcount!=3)return 1;
        }
        count+=n;
    }
    printf("4096 perception lists, %u inspected pointer records\n0064d3a5_TEST PASS\n",count);return 0;
}
