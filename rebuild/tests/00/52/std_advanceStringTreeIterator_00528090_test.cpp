// Owner 0x00523CF0 gained thing_manager.obj's RuntimeSaveEntities / SaveThingsOnLevelReadyForUnloading / OnLevelsUnload / OnLevelUnload
// (agent BEH53, 2026-12-07); this test does not run them, so their outside callees link to never-called stand-ins.
extern "C" void __cdecl beh53_not_called() {}
extern "C" unsigned char beh53_unused_data[8] = {0};
#pragma comment(linker,"/alternatename:?IsLevelPersistent@CThing@@QBE_NXZ=_beh53_not_called")
#pragma comment(linker,"/alternatename:?Kill@CThing@@QAEX_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?OnDeactivateEntity@CQuestManager@@QAEXAAVCThing@@_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?SetLevelPersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?UpdateDeaths@CThingManager@@QAEXXZ=_beh53_not_called")
#pragma comment(linker,"/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_beh53_unused_data")
#pragma comment(linker,"/alternatename:?g_bRuntimeSaveBinary@@3_NA=_beh53_unused_data")
#include "../tests/00/52/ThingManagerSerializerFixtureBoundaries.h"
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_fixture_unexpected_serializer_call")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_fixture_unexpected_serializer_call")
extern "C" void __cdecl outside();
#pragma comment(linker,"/alternatename:_range_advance=??$__advance@U?$_Rb_tree_iterator@VCCharString@@U?$_Const_traits@VCCharString@@@std@@@std@@I@std@@YAXAAU?$_Rb_tree_iterator@VCCharString@@U?$_Const_traits@VCCharString@@@std@@@0@IABUbidirectional_iterator_tag@0@@Z")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@copy_text@12")
#define TEST_RANGE_ADVANCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Text { unsigned value; };
struct Node { unsigned color; Node* parent; Node* left; Node* right; Text data; };
struct Iter { Node* node; };
static Node* fill(Node* nodes,unsigned lo,unsigned hi,Node* parent){
    if(lo==hi)return 0;
    unsigned i=(lo+hi)/2;
    Node* n=nodes+i;
    n->parent=parent;n->color=1;n->data.value=41+i;
    n->left=fill(nodes,lo,i,n);n->right=fill(nodes,i+1,hi,n);return n;
}
static unsigned copies;
extern "C" Text* __fastcall copy_text(Text* target,void*,const Text* input){
    *target=*input;++copies;return target;
}
static void require(bool condition){if(!condition)exit(7);}
#if defined(TEST_RANGE_DISTANCE)
extern "C" int __cdecl range_distance(const Iter&,const Iter&,const void*);
#elif defined(TEST_RANGE_ADVANCE)
extern "C" void __cdecl range_advance(Iter&,unsigned,const void*);
#else
extern "C" Text* __fastcall copy_uninitialized(Text*,Text*,Text*,const void*);
#endif
int main(){
    unsigned char tag=0;unsigned tests=0;
    for(unsigned n=0;n<=31;++n){
        Node nodes[31],header={0};
        header.parent=fill(nodes,0,n,&header);
        header.left=n?nodes:&header;header.right=n?nodes+n-1:&header;
        for(unsigned i=0;i<=n;++i)for(unsigned j=i;j<=n;++j){
            Iter begin={i==n?&header:nodes+i}, end={j==n?&header:nodes+j};
#if defined(TEST_RANGE_DISTANCE)
            require(range_distance(begin,end,&tag)==int(j-i));
#elif defined(TEST_RANGE_ADVANCE)
            range_advance(begin,j-i,&tag);require(begin.node==end.node);
#else
            Text values[32],out[33];
            for(unsigned k=0;k<32;++k)values[k].value=734+k;
            memset(out,0xab,sizeof out);copies=0;
            require(copy_uninitialized(values+i,values+j,out+1,&tag)==out+1+j-i && copies==j-i);
            for(unsigned k=0;k<33;++k)require(out[k].value==(k>=1&&k<1+j-i?734+i+k-1:0xababababu));
#endif
            ++tests;
        }
    }
    printf("00528090_TEST PASS %u cases\n",tests);return 0;
}

extern "C" void __cdecl outside(){exit(88);}
