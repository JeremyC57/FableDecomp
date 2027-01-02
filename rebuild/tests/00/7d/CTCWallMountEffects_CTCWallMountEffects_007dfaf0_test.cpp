// Behaviour test of 0x007DFAF0, the destructor that VC7.1 makes for CTCWallMountEffects, run on the object of 0x007DF610, which writes it together with the class table.
// The pointer to the acting creature ends first, then the definition loses one reference and is deleted with the last one, then the base class ends.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long D;
static char g_log[200]; static D* g_self;
static void Put(const char* what, void* at) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((char*)at - (char*)g_self)); }
extern "C" void __fastcall EndBase(void* self) { Put("base", self); }
extern "C" void __fastcall EndPointer(void* self) { Put("pointer", self); }
extern "C" void __fastcall DeleteDef(void* def) { sprintf(g_log + strlen(g_log), "%s ", ((D*)def)[1] == 0 && g_self[3] == (D)def ? "definition" : "WRONG"); }
extern "C" void __fastcall Trap(void*) { strcat(g_log, "TRAP "); }
extern "C" void __fastcall Subject(void* self);
int main()
{
    static void* const table[3] = { (void*)Trap, (void*)DeleteDef, (void*)Trap }; int fails = 0;
    for (D count = 0; count < 4; ++count) {   // 0: no definition; else the references to it, this object's one included
        D object[9], def[3] = { (D)table, count, 0x77 }; for (int k = 0; k < 9; ++k) object[k] = 0x1000 + k;
        object[3] = count ? (D)def : 0; g_self = object; g_log[0] = 0; Subject(object);
        const char* want = count == 1 ? "pointer+14 definition base+0 " : "pointer+14 base+0 ";
        if (strcmp(g_log, want)) { ++fails; printf("count %lu: %s, not %s\n", count, g_log, want); }
        if (count && def[1] != count - 1 || def[2] != 0x77) { ++fails; printf("count %lu: the definition has %lu\n", count, def[1]); }
        for (int k = 0; k < 9; ++k) if (object[k] != (k == 3 ? 0 : 0x1000 + k)) { ++fails; printf("count %lu: word %d is %lx\n", count, k, object[k]); }
    }
    printf(fails ? "FAIL\n" : "007dfaf0_TEST PASS\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:@Subject@4=??1CTCWallMountEffects@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@4")
// The other names belong to functions of that file which this test does not call.
extern "C" void __cdecl Outside() { printf("a function outside the test was called\n"); exit(1); }
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
class CWallMountEffectsDef;
template <> bool CDefClassBase::GetSubDef(CDefPointer<CWallMountEffectsDef const>*) const { Outside(); return false; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_Outside")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Outside")
#pragma comment(linker, "/alternatename:??_GCTCWallMountEffects@@UAEPAXI@Z=_Outside")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Outside")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCWallMountEffects@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCWallMountEffects@@UBE?AVCCharString@@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCWallMountEffects@@UBE?AW4ETCInterfaceType@@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCWallMountEffects@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCWallMountEffects@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCWallMountEffects@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCWallMountEffects@@UAEXAAVCPersistContext@@_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Outside")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Outside")
