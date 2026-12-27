// Behaviour test for 0x00728000: CTCRandomAppearanceMorph::CTCRandomAppearanceMorph(CThing& thing) -- an empty morph set, a seed taken from the seed of the world, which moves on; registers with
// It links the row's own object. Expected from the code of Fable.exe: the base, two class tables, empty members, a morph set of 24 zero bytes, the seed of the world as it was, the next seed for the world, then the registration.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300], g_thing[0x100], g_graphic[0x80];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* Table0[];
#pragma comment(linker, "/alternatename:_Table0=??_7CTCRandomAppearanceMorph@@6BCTCAppearanceMorphBase@@@")
extern "C" void* Table1[];
#pragma comment(linker, "/alternatename:_Table1=??_7CTCRandomAppearanceMorph@@6BCAGraphicAppearanceComponent@NGraphicAppearance@@@")
extern "C" void* Table2[];
#pragma comment(linker, "/alternatename:_Table2=??_7CAGraphicAppearanceComponent@NGraphicAppearance@@6B@")
// What the constructor has to leave: memory that it does not name keeps the 0xAB that it had.
static char g_want[sizeof g_object];
static void Prepare() { memset(g_object, 0xAB, sizeof g_object); memset(g_want, 0xAB, sizeof g_want); g_log[0] = 0; }
template<class T> static void Want(int offset, T value) { memcpy(g_want + offset, &value, sizeof value); }
static void Zero(int offset, int size) { memset(g_want + offset, 0, size); }
static void Compare() { for (int i = 0; i < (int)sizeof g_object; ++i) if (g_object[i] != g_want[i]) { ++g_fails; printf("offset %x is %02x, expected %02x\n", i, (unsigned char)g_object[i], (unsigned char)g_want[i]); } }
extern "C" void* __fastcall Function(void* object, void* edx, void* thing);
extern "C" void* __fastcall Base(void* object, void*, void* thing) { Log("base", object); CHECK(thing == g_thing); At<void*>(object, 4) = thing; return object; }
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=@Base@12")
extern "C" void __fastcall Register(void* graphic, void*, void* component) { Log("register", component); CHECK(graphic == g_graphic && At<void**>(component, 0) == Table1); }
#pragma comment(linker, "/alternatename:?RegisterComponent@CTCGraphicAppearance@NGraphicAppearance@@QAEXAAVCAGraphicAppearanceComponent@2@@Z=@Register@12")
static char g_set[0x18], g_game[0x16140]; static bool g_memory;
void* operator new(unsigned int size) { Log("new"); CHECK(size == 0x18); memset(g_set, 0xCC, sizeof g_set); return g_memory ? g_set : 0; }
extern "C" void __fastcall Reset(void* pointer, void*, void* set) { Log("reset", pointer); static const char none[0x18] = { 0 }; CHECK(set == (g_memory ? g_set : 0)); if (g_memory) CHECK(!memcmp(g_set, none, 0x18)); }
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAEXPAVCMeshMorphSet@CTCAppearanceMorphBase@@@Z=@Reset@12")
extern "C" void* __fastcall PeekComponent(void* thing) { CHECK(thing == g_thing); return g_game; }
#pragma comment(linker, "/alternatename:?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ=@PeekComponent@4")
extern "C" long __fastcall Rotate(unsigned long value) { Log("rotate"); return value ^ 0x12345678; }                     // a stand-in, not the real one
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Rotate@4")
#pragma comment(linker, "/alternatename:@Function@12=??0CTCRandomAppearanceMorph@@QAE@AAVCThing@@@Z")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCRandomAppearanceMorph@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCRandomAppearanceMorph@@UAEXABVCTCBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DoMorphUpdate@CTCAppearanceMorphBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCRandomAppearanceMorph@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCAppearanceMorphBase@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshTextureMorphs@CTCRandomAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CTCRandomAppearanceMorph@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTexturesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAppearanceSentEveryRenderFrame@CAGraphicAppearanceComponent@NGraphicAppearance@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCRandomAppearanceMorph@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceClear@CTCRandomAppearanceMorph@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceDraw@CTCRandomAppearanceMorph@@UAE_NAAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@3@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCRandomAppearanceMorph@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCRandomAppearanceMorph@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
void operator delete(void*) { CHECK(false); }
int main()
{
    At<void*>(g_thing, 0x64) = g_graphic;
    static const unsigned long seeds[] = { 0, 1, 0x80000000, 4711 };
    for (int k = 0; k < 8; ++k) {
        unsigned long seed = seeds[k >> 1]; g_memory = (k & 1) != 0; At<unsigned long>(g_game, 0x1613C) = seed;
        Prepare(); void* made = Function(g_object, 0, g_thing); CHECK(made == g_object); EXPECT("base+0 new reset+10 rotate register+c ");
        Want(0, (void*)Table0); Want(4, (void*)g_thing); Want(0xC, (void*)Table1); Zero(0x10, 8); Want(0x18, seed); Zero(0x1C, 16); Compare(); CHECK(At<unsigned long>(g_game, 0x1613C) == ((seed * 0x24A1 + 0x24DF) ^ 0x12345678));
    }
    printf(g_fails ? "00728000_TEST FAIL\n" : "00728000_TEST PASS\n");
    return g_fails ? 1 : 0;
}
