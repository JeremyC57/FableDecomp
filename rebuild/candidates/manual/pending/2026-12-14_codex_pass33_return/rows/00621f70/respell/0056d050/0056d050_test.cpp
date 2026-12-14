#define FABLE_TEST_LINK_SUBJECT
// Flags: /O2 /Oy /W3
// Leaf: ??$GetPFirstThing@VCThingFilter_HasScriptName@@VCThing@@@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@@PAPAVCThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include <cstdio>
#include <cassert>
#include <cstring>
struct Node{Node* next;Node* prev;CClass* value;};
static Node* sentinel;
static unsigned calls,lookups;
inline const std::list<CClass*>& CThingSearchTools::PeekClassList()const {++lookups;return reinterpret_cast<const std::list<CClass*>&>(sentinel);}
inline bool CThingFilter_HasScriptName::operator()(const CThing& actor)const {++calls;return reinterpret_cast<const unsigned char*>(&actor)[0x74]!=0;}
struct Tests : CThingSearchTools{using CThingSearchTools::PeekClassList;};
int main(){
    unsigned cases=0;unsigned long search[12]={0},filter[2]={0},storage[3][40];
    Node nodes[4]={0};sentinel=nodes;
    CThingSearchTools& scanner=*reinterpret_cast<CThingSearchTools*>(search);
    const CThingFilter_HasScriptName& pred=*reinterpret_cast<CThingFilter_HasScriptName*>(filter);
    memset(storage,0,sizeof(storage));assert(!pred(*reinterpret_cast<CThing*>(storage)));
    assert(&reinterpret_cast<Tests*>(search)->PeekClassList()==reinterpret_cast<const std::list<CClass*>*>(&sentinel));
    for(unsigned state=0;state<256;++state)for(unsigned flags=0;flags<8;++flags)for(unsigned count=0;count<=3;++count) {
        for(unsigned j=0;j<=count;++j){nodes[j].next=nodes+(j+1)%(count+1);nodes[j].prev=nodes+(j+count)%(count+1);}
        CThing* original=reinterpret_cast<CThing*>(search);CThing* got=original;CThing* expected=0;unsigned accepted=0;
        for(unsigned i=0;i<count;++i){
            unsigned char bits=(unsigned char)(state+13*i);
            unsigned char* actor=reinterpret_cast<unsigned char*>(storage[i]);
            actor[0x91]=bits;actor[0x74]=(flags>>i)&1;
            nodes[i+1].value=reinterpret_cast<CClass*>(actor);
            if(!expected && (bits&0x2d)==0xc) {++accepted;if(actor[0x74])expected=reinterpret_cast<CThing*>(actor);}
        }
        calls=lookups=0;bool found=scanner.GetPFirstThing(pred,&got);
        assert(found==(expected!=0)&&got==(expected?expected:original)&&lookups==1&&calls==accepted);++cases;
    }
    printf("0056d050_TEST PASS %u class-list searches\n",cases);return 0;
}
