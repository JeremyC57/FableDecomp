// Behaviour test for 0x00753170: CTCLook::CTCLook(CThing& thing) -- looks straight ahead, not turning; registers with the graphic appearance of the thing
// It links the row's own object. Expected from the code of Fable.exe: the base, two class tables, the members as listed in main, then the registration; a creature (bit 3 at +0x6C of the thing) is kept as PParentCreature; the flag 0x013BAD59 is set.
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
#pragma comment(linker, "/alternatename:_Table0=??_7CTCLook@@6BCTCBase@@@")
extern "C" void* Table1[];
#pragma comment(linker, "/alternatename:_Table1=??_7CTCLook@@6BCAGraphicAppearanceComponent@NGraphicAppearance@@@")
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
bool g_bLookConstructedOnce;                                                        // 0x013BAD59
#pragma comment(linker, "/alternatename:@Function@12=??0CTCLook@@QAE@AAVCThing@@@Z")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CTCLook@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCLook@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCLook@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCLook@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTexturesUsed@CAGraphicAppearanceComponent@NGraphicAppearance@@UBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCLook@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAppearanceSentEveryRenderFrame@CAGraphicAppearanceComponent@NGraphicAppearance@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceClear@CTCLook@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAppearanceDraw@CTCLook@@UAE_NAAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@3@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCLook@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCLook@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
void operator delete(void*) { CHECK(false); }
int main()
{
    At<void*>(g_thing, 0x64) = g_graphic;
    for (int k = 0; k < 4; ++k) {
        bool creature = (k & 1) != 0; g_bLookConstructedOnce = (k & 2) != 0; At<unsigned long>(g_thing, 0x6C) = creature ? 0xFFFFFFFF : ~8UL;
        Prepare(); void* made = Function(g_object, 0, g_thing); CHECK(made == g_object); EXPECT("base+0 register+c "); CHECK(g_bLookConstructedOnce);
        Want(0, (void*)Table0); Want(4, (void*)g_thing); Want(0xC, (void*)Table1); Want(0x10, creature ? (void*)g_thing : 0); Zero(0x14, 0x2C); Zero(0x40, 2); Want(0x44, 1.0f); Want(0x48, 1L); Want(0x4C, 1L);
        Want(0x50, true); Zero(0x54, 16); Want(0x64, 0x17L); Zero(0x68, 12); Want(0x80, true); Zero(0x84, 8); Zero(0x8C, 12); Zero(0x9C, 4); Zero(0xA0, 13); Zero(0xB0, 4); Want(0xB8, false); Zero(0xBC, 16); Want(0xCC, true); Compare();
    }
    printf(g_fails ? "00753170_TEST FAIL\n" : "00753170_TEST PASS\n");
    return g_fails ? 1 : 0;
}
