// Exercises the original table OnInitialActivate with no free action points.
// The production TU retains its physical LowerBound lookup and vector clear.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker,"/alternatename:@Activate@8=?OnInitialActivate@CTCTavernTable@@UAEXXZ")
#pragma comment(linker,"/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeName@16")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@XZ=@MakeName@16")
#pragma comment(linker,"/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPtr@8")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@DropName@8")
#pragma comment(linker,"/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker,"/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?GFCharStringToInt@@YIJABVCCharString@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?GetFreeNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@VCCharString@@AAJJ_N@Z=@FreePoint@36")
#pragma comment(linker,"/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:?GetName@CTCNamedUserActionPoints@@QAEXJAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:?GetSubString@CCharString@@QBE?AV1@KK@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?GetTankardName@CTCTavernTable@@QAE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?SetPOwner@CTCOwnedEntity@@QAEXPAVCThing@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?_M_fill_insert@?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAEXPAPAVCThingAICreature@@IABQAV3@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?_M_fill_insert@?$vector@_NV?$allocator@_N@std@@@std@@QAEXPA_NIAB_N@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?resize@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXI@Z=_Unexpected")

extern "C" void __cdecl Unexpected() { abort(); }
extern "C" void __fastcall Activate(void*,void*);
struct Entry { int id; void* obj; };
struct Str { const char* str; };
struct Ptr { void* vt; void* obj; };
static int failure,calls,strLive,dropped;
#define CHECK(x) do{if(!(x)){++failure;printf("fail line %d\n",__LINE__);}}while(0)
static unsigned long table[28], owner[64], points;
static Ptr preallocated[3];static Entry key;
extern "C" void* __fastcall MakeName(Str* result,void*,const char* value,long len) { CHECK(len==-1);result->str=value;++strLive;return result; }
extern "C" void __fastcall DropName(Str*,void*) { --strLive; }
extern "C" void __fastcall DropPtr(Ptr* p,void*) { CHECK(p>=preallocated && p<preallocated+3);++dropped; }
extern "C" bool __fastcall FreePoint(void* self,void*,void* object,void*,void*,Str name,long*,long zero,bool reserve)
{ CHECK(self==&points && object==owner && strcmp(name.str,"DUMMY_POINT_TANKARD_")==0 && zero==0 && !reserve);++calls;--strLive;return false;}
static void* __fastcall DestroyElement(Ptr* item,void*,unsigned int flags)
{
    CHECK(flags==0 && item>=preallocated && item<preallocated+3);
    ++dropped;
    return item;
}
static void* pointerVtable[] = { reinterpret_cast<void*>(&DestroyElement) };
int main()
{
    for(int i=0;i<=3;++i) {
        memset(table,0,sizeof(table));memset(owner,0,sizeof(owner));calls=strLive=dropped=0;
        key.id=46;key.obj=&points;owner[(0x20/4)+1]=1UL<<14;owner[0x44/4]=(unsigned long)&key;owner[0x48/4]=(unsigned long)(&key+1);
        table[1]=(unsigned long)owner;((unsigned char*)table)[12]=1;table[0x40/4]=7;
        table[0x1c/4]=(unsigned long)preallocated;table[0x20/4]=(unsigned long)(preallocated+i);table[0x24/4]=(unsigned long)(preallocated+3);
        for(int j=0;j<i;++j) preallocated[j].vt=pointerVtable;
        Activate(table,0);
        CHECK(calls==1 && dropped==i && strLive==0 && !((unsigned char*)table)[12] && !table[0x40/4]);
        CHECK(table[0x20/4]==(unsigned long)preallocated && table[0x24/4]==(unsigned long)(preallocated+3));
    }
    if(failure)return 1;puts("007b90f0_TEST PASS original table early exit, four prior tankard counts and owner lookup");return 0;
}
