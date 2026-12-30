// Behaviour test for 0x00706E00: CTCHeroAttachableAppearanceModifiers' destructor
// A living owner's graphic appearance loses the component; then the members go last to first, each block freed once, and the base.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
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
static char g_thing[0xA0], g_self[0x4C], g_head[0x14], g_node[0x14]; static int g_graphic, g_sets; static char g_blocks[5][16];
extern "C" { extern void* g_table0[]; extern void* g_table12[]; extern void* g_component[]; }
#pragma comment(linker, "/alternatename:_g_table0=??_7CTCHeroAttachableAppearanceModifiers@@6BCTCBase@@@")
#pragma comment(linker, "/alternatename:_g_table12=??_7CTCHeroAttachableAppearanceModifiers@@6BCAGraphicAppearanceComponent@NGraphicAppearance@@@")
#pragma comment(linker, "/alternatename:_g_component=??_7CAGraphicAppearanceComponent@NGraphicAppearance@@6B@")
class CTCHeroAttachableAppearanceModifiers { public: class CModifierGraphic; }; typedef CTCHeroAttachableAppearanceModifiers::CModifierGraphic Graphic;
namespace std { struct __false_type { }; template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
template<> void __fastcall std::__destroy_aux(Graphic* first, Graphic* last, const std::__false_type& tag) { CHECK(first == (Graphic*)g_blocks[0] && last == (Graphic*)(g_blocks[0] + 9) && &tag != 0); Log("graphics"); }
extern "C" void __fastcall Unregister(void* graphic, void*, char* component) { CHECK(graphic == &g_graphic && component == g_self + 0xC && At<void*>(g_self, 0) == g_table0 && At<void*>(component, 0) == g_table12); Log("unregister"); }
extern "C" void __fastcall Lists(char* lists) { CHECK(lists == g_self + 0x30); Log("lists"); }
extern "C" void __fastcall Base(char* self) { CHECK(self == g_self && At<void*>(self, 0xC) == g_component); Log("base"); }
extern "C" void __fastcall FreeString(void*) { ++g_sets; }
#pragma comment(linker, "/alternatename:?UnregisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXAAVCAGraphicAppearanceComponent@2@@Z=@Unregister@12")
#pragma comment(linker, "/alternatename:??1?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@QAE@XZ=@Lists@4")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static void SetUp(bool dead, bool blocks) { memset(g_self, 0, sizeof g_self); At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x64) = &g_graphic; g_thing[0x91] = dead ? 0x5B : 0x5A; At<char*>(g_self, 0x3C) = g_blocks[0]; At<char*>(g_self, 0x40) = g_blocks[0] + 9; if (blocks) At<char*>(g_self, 0x18) = g_blocks[1];
    At<char*>(g_self, 0x24) = g_head; At<char*>(g_head, 8) = At<char*>(g_head, 0xC) = g_head; Fresh(); g_sets = 0; if (blocks) { char* n = g_node; memset(n, 0, 0x14); At<char*>(g_head, 4) = At<char*>(g_head, 8) = At<char*>(g_head, 0xC) = n; At<char*>(n, 4) = g_head; At<long>(g_self, 0x28) = 1; } }
static void Released(bool blocks) { CHECK(g_frees == (blocks ? 4 : 2) && g_sets == (blocks ? 1 : 0)); if (blocks) CHECK(g_freed[0] == g_blocks[0] && g_freed[1] == g_node && g_freed[2] == g_head && g_freed[3] == g_blocks[1]); else CHECK(g_freed[0] == g_blocks[0] && g_freed[1] == g_head); CHECK(At<char*>(g_head, 8) == g_head && At<char*>(g_head, 0xC) == g_head && At<char*>(g_head, 4) == 0 && At<long>(g_self, 0x28) == 0); }

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CTCHeroAttachableAppearanceModifiers@@UAE@XZ")
int main()
{
    for (int dead = 0; dead < 2; ++dead) for (int blocks = 0; blocks < 2; ++blocks) { SetUp(dead != 0, blocks != 0); Poison(); Function(g_self); EXPECT(dead ? "graphics lists base " : "unregister graphics lists base "); Released(blocks != 0); }
    SetUp(false, false); At<char*>(g_self, 0x24) = 0; At<char*>(g_self, 0x3C) = g_blocks[0]; Poison(); Function(g_self); EXPECT("unregister graphics lists base "); CHECK(g_frees == 1);
    printf(g_fails ? "00706e00_TEST FAIL\n" : "00706e00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
