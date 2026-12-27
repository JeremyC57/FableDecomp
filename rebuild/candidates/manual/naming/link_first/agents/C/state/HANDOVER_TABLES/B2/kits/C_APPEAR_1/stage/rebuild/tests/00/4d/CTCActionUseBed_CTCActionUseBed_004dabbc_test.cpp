// Behaviour test for 0x004DABBC: CTCActionUseBed::CTCActionUseBed(CThing& thing) -- a bed that nobody uses, which the hero may use
// It links the row's own object. Expected from the code of Fable.exe: the base, the class table, nobody in the bed (-1), no cost, usable by the hero, and two pointers made from no thing.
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
#pragma comment(linker, "/alternatename:_Table0=??_7CTCActionUseBed@@6B@")
// What the constructor has to leave: memory that it does not name keeps the 0xAB that it had.
static char g_want[sizeof g_object];
static void Prepare() { memset(g_object, 0xAB, sizeof g_object); memset(g_want, 0xAB, sizeof g_want); g_log[0] = 0; }
template<class T> static void Want(int offset, T value) { memcpy(g_want + offset, &value, sizeof value); }
static void Zero(int offset, int size) { memset(g_want + offset, 0, size); }
static void Compare() { for (int i = 0; i < (int)sizeof g_object; ++i) if (g_object[i] != g_want[i]) { ++g_fails; printf("offset %x is %02x, expected %02x\n", i, (unsigned char)g_object[i], (unsigned char)g_want[i]); } }
extern "C" void* __fastcall Function(void* object, void* edx, void* thing);
extern "C" void* __fastcall Base(void* object, void*, void* thing) { Log("base", object); CHECK(thing == g_thing); At<void*>(object, 4) = thing; return object; }
#pragma comment(linker, "/alternatename:??0CTCActionUseBase@@QAE@AAVCThing@@@Z=@Base@12")
extern "C" void* __fastcall PointerCreated(void* pointer, void*, void* thing) { Log("pointer", pointer); CHECK(!thing); memset(pointer, 0x11, 8); return pointer; }
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@PointerCreated@12")
#pragma comment(linker, "/alternatename:@Function@12=??0CTCActionUseBed@@QAE@AAVCThing@@@Z")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCActionUseBed@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCActionUseBed@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCActionUseBase@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWhenToActivate@CTCActionUseBase@@UBE?AW4EWhenToActivate@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCActionUseBed@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCActionUseBed@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess@CTCActionUseBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsableWhileThingPerformingAction@CTCActionUseBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnActionUse@CTCActionUseBed@@UAEXAAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCActionUseBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCActionUseBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCActionUseBed@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
void operator delete(void*) { CHECK(false); }
int main()
{
    Prepare(); void* made = Function(g_object, 0, g_thing); CHECK(made == g_object); EXPECT("base+0 pointer+23 pointer+2b "); Want(0, (void*)Table0); Want(4, (void*)g_thing);
    Zero(0x14, 4); Want(0x18, -1L); Zero(0x1C, 4); Want(0x20, true); Zero(0x21, 2); memset(g_want + 0x23, 0x11, 16); Compare();
    printf(g_fails ? "004dabbc_TEST FAIL\n" : "004dabbc_TEST PASS\n");
    return g_fails ? 1 : 0;
}
