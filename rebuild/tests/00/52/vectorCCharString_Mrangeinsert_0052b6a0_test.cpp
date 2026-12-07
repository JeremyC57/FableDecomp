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
#pragma comment(linker,"/alternatename:@run_insert@24=??$_M_range_insert@U?$_Rb_tree_iterator@VCCharString@@U?$_Const_traits@VCCharString@@@std@@@std@@@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXPAVCCharString@@U?$_Rb_tree_iterator@VCCharString@@U?$_Const_traits@VCCharString@@@std@@@1@1ABUbidirectional_iterator_tag@1@@Z")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@copy_text@12")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@assign_text@12")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@destroy_text@4")
#include <stdio.h>
#include <stdlib.h>
struct Text {unsigned value;};
struct Vector {Text* first;Text* end;Text* limit;};
struct Node {unsigned color;Node* parent;Node* left;Node* right;Text data;};
struct Iterator {Node* p;};
static unsigned copied,assigned,freed;
extern "C" Text* __fastcall copy_text(Text* dest,void*,const Text* src){++copied;*dest=*src;return dest;}
extern "C" Text* __fastcall assign_text(Text* dest,void*,const Text* src){++assigned;*dest=*src;return dest;}
// The production vector clears its old allocation and invokes this destructor for each prior element.
extern "C" void __fastcall destroy_text(Text*) { ++freed; }
extern "C" void __fastcall run_insert(Vector*,void*,Text*,Iterator,Iterator,const void*);
static Node* fill(Node* nodes,unsigned lo,unsigned hi,Node* parent){
    if(lo==hi)return 0;
    unsigned i=(lo+hi)/2;Node* p=&nodes[i];p->parent=parent;p->color=1;p->data.value=70+i;
    p->left=fill(nodes,lo,i,p);p->right=fill(nodes,i+1,hi,p);return p;
}
static void check(bool ok,unsigned line){if(!ok){printf("failed at %u\n",line);exit(3);}}
#define CHECK(x) check(!!(x),__LINE__)
int main(){
 Node nodes[7],header={0};header.parent=fill(nodes,0,7,&header);header.left=nodes;header.right=nodes+6;unsigned char tag=0;
 unsigned cases=0;
 for(unsigned used=0;used<6;++used)for(unsigned capacity=used;capacity<=8;++capacity)
 for(unsigned position=0;position<=used;++position)for(unsigned left=0;left<=7;++left)for(unsigned right=left;right<=7;++right){
    unsigned count=right-left;
    Vector v;v.first=capacity?(Text*)malloc(capacity*sizeof(Text)):0;v.end=v.first+used;v.limit=v.first+capacity;
    for(unsigned j=0;j<used;++j)v.first[j].value=20+j;
    Text* allocation=v.first;Iterator first={left==7?&header:nodes+left},last={right==7?&header:nodes+right};
    copied=assigned=freed=0;run_insert(&v,0,v.first+position,first,last,&tag);
    CHECK((unsigned)(v.end-v.first)==used+count);
    for(unsigned k=0;k<used+count;++k)CHECK(v.first[k].value==(k<position?20+k:k<position+count?70+left+k-position:20+k-count));
    if(capacity>=used+count){CHECK(v.first==allocation);CHECK(unsigned(v.limit-v.first)==capacity);CHECK(freed==0);}
    else{CHECK(v.first!=allocation);CHECK(unsigned(v.limit-v.first)==used+(used>count?used:count));CHECK(freed==used);}
    free(v.first);++cases;
 }
 printf("0052b6a0_TEST PASS (%u tree ranges)\n",cases);return 0;
}
