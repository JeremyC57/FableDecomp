// Standalone original-object ABI test. Unexercised game virtuals are fatal
// tripwires. Only the indicated production member is defined by the row.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int bad, calls;
#define CHECK(v) do { if (!(v)) { ++bad; printf("failure line %d\n",__LINE__); } } while(0)
struct Text { const char* text; };
struct Object { unsigned long words[16]; };
static Object owner;
extern "C" void __cdecl Unexpected() { abort(); }
#pragma comment(linker,"/alternatename:@Construct@12=??0CTCTavernBar@@QAE@AAVCThing@@@Z")
extern "C" void* __fastcall Construct(void*,void*,Object*);
#pragma comment(linker,"/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@InitPointer@8")
#pragma comment(linker,"/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@InitBase@12")
#pragma comment(linker,"/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:??1CTCBase@@UAE@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker,"/alternatename:??_GCTCTavernBar@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?GetClassTypeName@CTCTavernBar@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:?GetInterfaceType@CTCTavernBar@@UBE?AW4ETCInterfaceType@@XZ=_Unexpected")
#pragma comment(linker,"/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?OnInitialActivate@CTCTavernBar@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker,"/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker,"/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unexpected")

extern "C" void* __fastcall NewBar(Object* bar,void*,Object* parent) {
    CHECK(parent==&owner);++calls;bar->words[0]=0xfedcu;return bar;
}
extern "C" Text* __fastcall MakeText(Text* out,void*,const char* text,long count) {
    CHECK(count==-1); CHECK(strcmp(text,"CTCTavernBar")==0); ++calls; out->text=text; return out;
}
extern "C" Object* __fastcall InitBase(Object* self,void*,Object* parent) {
    CHECK(parent==&owner); ++calls; self->words[0]=0;self->words[1]=(unsigned long)parent;self->words[2]=0;return self;
}
extern "C" void* __fastcall InitPointer(unsigned long* ptr,void*) {
    ++calls;ptr[0]=0;ptr[1]=0;return ptr;
}
int main()
{
    Object out; memset(&out,0xa5,sizeof(out)); CHECK(Construct(&out,0,&owner)==&out); CHECK(calls==2 && out.words[0] && out.words[1]==(unsigned long)(&owner)); CHECK(out.words[3]==0 && out.words[4]==0 && out.words[5]==0 && out.words[6] && out.words[7]==0); CHECK(out.words[8]==0xa5a5a5a5u);
    if(bad) return 1; puts("007b9fc0_TEST PASS original production interface and boundary state");
    return 0;
}
