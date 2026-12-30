// Behaviour test for 0x00706D10: CTCHeroAttachableAppearanceModifiers' constructor
// Base, both class tables, the numbers and lists cleared, the set with its own header node, three empty lists in one block; last the component is registered with the graphic appearance of the owner.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCHeroAttachableAppearanceModifiers@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCTCHeroAttachableAppearanceModifiers@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCHeroAttachableAppearanceModifiers@@UAEXABVCTCBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCHeroAttachableAppearanceModifiers@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCHeroAttachableAppearanceModifiers@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCHeroAttachableAppearanceModifiers@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CTCHeroAttachableAppearanceModifiers@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTexturesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCHeroAttachableAppearanceModifiers@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCHeroAttachableAppearanceModifiers@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAppearanceSentEveryRenderFrame@CAGraphicAppearanceComponent@NGraphicAppearance@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCHeroAttachableAppearanceModifiers@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceClear@CTCHeroAttachableAppearanceModifiers@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceDraw@CTCHeroAttachableAppearanceModifiers@@UAE_NAAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@3@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCHeroAttachableAppearanceModifiers@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCHeroAttachableAppearanceModifiers@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
static char g_thing[0x70], g_self[0x4C]; static int g_graphic;
extern "C" void* __fastcall Function(void* self, void*, void* owner);
#pragma comment(linker, "/alternatename:@Function@12=??0CTCHeroAttachableAppearanceModifiers@@QAE@AAVCThing@@@Z")
extern "C" { extern void* g_table0[]; extern void* g_table12[]; extern void* g_component[]; }
#pragma comment(linker, "/alternatename:_g_table0=??_7CTCHeroAttachableAppearanceModifiers@@6BCTCBase@@@")
#pragma comment(linker, "/alternatename:_g_table12=??_7CTCHeroAttachableAppearanceModifiers@@6BCAGraphicAppearanceComponent@NGraphicAppearance@@@")
#pragma comment(linker, "/alternatename:_g_component=??_7CAGraphicAppearanceComponent@NGraphicAppearance@@6B@")
extern "C" void* __fastcall Base(char* self, void*, void* owner) { CHECK(self == g_self && owner == g_thing); At<void*>(self, 4) = owner; Log("base"); return self; }
extern "C" void __fastcall Register(void* graphic, void*, char* component) { CHECK(graphic == &g_graphic && component == g_self + 0xC && At<void*>(component, 0) == g_table12); Log("register"); }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@Base@12")
#pragma comment(linker, "/alternatename:?RegisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXAAVCAGraphicAppearanceComponent@2@@Z=@Register@12")
int main()
{
    memset(g_self, 0x5B, sizeof g_self); At<void*>(g_thing, 0x64) = &g_graphic; Fresh(); Poison(); CHECK(Function(g_self, 0, g_thing) == g_self); EXPECT("base register "); CHECK(g_mallocs == 2 && g_frees == 0);
    CHECK(At<void*>(g_self, 0) == g_table0 && At<long>(g_self, 0x10) == 0 && g_self[0x14] == 0x58); int i; for (i = 0x18; i < 0x24; i += 4) CHECK(At<long>(g_self, i) == 0); for (i = 0x3C; i < 0x48; i += 4) CHECK(At<long>(g_self, i) == 0); CHECK(At<long>(g_self, 0x48) == 0x5B5B5B5B);
    char* head = At<char*>(g_self, 0x24); CHECK(head[0] == 0 && At<void*>(head, 4) == 0 && At<void*>(head, 8) == head && At<void*>(head, 0xC) == head && At<long>(g_self, 0x28) == 0);
    Vec v = At<Vec>(g_self, 0x30); CHECK(v.Last == v.First + 36 && v.End == v.Last && v.First != head); for (i = 0; i < 9; ++i) CHECK(((long*)v.First)[i] == 0);
    printf(g_fails ? "00706d10_TEST FAIL\n" : "00706d10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
