// Links the row's object: CAIStateGroup_Clean::OnReplace. Kneeling down (+0x15) is broken off; from cleaning (+0x14) the creature stands up with an animation of its own, given to the brain if it is free for it.
// Then the next cleaning is set 100 seconds on (+0x18), a new idle is chosen and the item in the right hand is destroyed.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?OnReplace@CAIStateGroup_Clean@@UAEXXZ")
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static long g_map[5][2]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
static char g_brain[0x20];
static void Group() { Clear(); std::memset(g_brain, 0, sizeof g_brain); At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_thing; }        // the state group, its brain and the brain's creature
static int g_strings = 0;                                             // how many strings live; a string of this test holds the pointer to its text
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall FreeString(const char** self) { --g_strings; *self = "freed"; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
extern "C" void __fastcall Destroy(void* self, int, const char** slot) { CHECK(self == g_self); Log("destroy:%s", *slot); }
#pragma comment(linker, "/alternatename:?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z=@Destroy@12")
extern "C" { long ConstantFPS = 30; }
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_ConstantFPS")
extern "C" long __fastcall Now() { return 5000; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Now@0")
static bool g_busy, g_free; static long g_id; static char g_current[4], g_clone[8], g_idle[4]; static void *g_action, *g_output; static int g_blocks = 0;
void* operator new(size_t size) { ++g_blocks; return std::malloc(size); }
void operator delete(void* p) { --g_blocks; std::free(p); }
extern "C" void __fastcall Finish(void* self) { CHECK(self == g_thing); Log("finish"); }
#pragma comment(linker, "/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=@Finish@4")
extern "C" bool __fastcall Busy(const void* self) { CHECK(self == g_thing); return g_busy; }
#pragma comment(linker, "/alternatename:?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ=@Busy@4")
extern "C" long __fastcall ActionID(const void* self) { CHECK(self == g_current); return g_id; }
#pragma comment(linker, "/alternatename:?GetActionID@CCreatureActionBase@@QBEJXZ=@ActionID@4")
extern "C" void* __fastcall MakeOutput(void* self) { std::memset(self, 0, 0x48); At<long>(self, 0) = 0x10; g_output = self; return self; }
#pragma comment(linker, "/alternatename:??0CBrainOutput@@QAE@XZ=@MakeOutput@4")
extern "C" void __fastcall PointerGone(void* self) { CHECK(self == (char*)g_output + 0x40); Log("output"); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerGone@4")
extern "C" void* __fastcall MakeAction(void* self, int, void* creature, const char** name, const long* sound, bool a, bool b, bool c, long d, long e)
{ CHECK(creature == g_thing && sound[0] == 0 && sound[1] == 0 && !a && b && !c && d == 0 && e == 0); Log("%s", *name); At<void*>(self, 0) = g_table; g_action = self; return self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z=@MakeAction@40")
extern "C" void __fastcall ActionGone(void* self) { CHECK(self == g_action); Log("gone"); }
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@ActionGone@4")
static void* __fastcall Clone(const void* self) { CHECK(self == g_action); At<void*>(g_clone, 0) = g_table + 20; return g_clone; }
static void __fastcall CloneGone(void* self, int, unsigned int flags) { CHECK(self == g_clone && flags == 1); Log("clonegone"); }
extern "C" bool __fastcall Free(const void* self, int, const void* action) { CHECK(self == g_thing && action == g_action); return g_free; }
#pragma comment(linker, "/alternatename:?IsFreeToPerformAction@CThingCreatureBase@@QBE_NABVCCreatureActionBase@@@Z=@Free@12")
extern "C" void __fastcall SetOutput(void* self, int, const void* output) { CHECK(self == g_brain && output == g_output && At<long>(output, 0) == 0x18 && At<void*>(output, 0x20) == g_clone); Log("set"); }
#pragma comment(linker, "/alternatename:?SetOutput@CAIBrain@@QAEXABVCBrainOutput@@@Z=@SetOutput@12")
extern "C" void __fastcall Choose(void* self) { CHECK(self == g_idle); Log("idle"); }
#pragma comment(linker, "/alternatename:?ChooseNewIdle@CTCIdleScheduler@@QAEXXZ=@Choose@4")
static void Set(bool kneeling, bool cleaning) { Group(); g_table[11] = (void*)Clone; g_table[20] = (void*)CloneGone; At<char>(g_self, 0x14) = cleaning; At<char>(g_self, 0x15) = kneeling; At<long>(g_self, 0x1C) = 7; Component(g_thing, 0xD3, g_idle); At<void*>(g_thing, 0x100) = g_current; g_busy = g_free = true; g_id = 7; }
#define RUN(expected) Row(g_self); EXPECT(expected); CHECK(At<long>(g_self, 0x1C) == -1 && At<long>(g_self, 0x18) == 8000 && g_strings == 0 && g_blocks == 0)
int main()
{
    Set(false, false); RUN("idle destroy:CARRY_SLOT_RIGHT_HAND "); Component(g_thing, 0xD3, 0); RUN("destroy:CARRY_SLOT_RIGHT_HAND ");
    Set(true, true); RUN("finish idle destroy:CARRY_SLOT_RIGHT_HAND "); CHECK(At<char>(g_self, 0x14) == 1 && At<char>(g_self, 0x15) == 0);
    Set(false, true); RUN("finish ST_WASH_FLOOR_OUTOF set gone output clonegone idle destroy:CARRY_SLOT_RIGHT_HAND "); CHECK(At<char>(g_self, 0x14) == 0);
    Set(false, true); g_id = 8; g_free = false; RUN("ST_WASH_FLOOR_OUTOF gone output idle destroy:CARRY_SLOT_RIGHT_HAND "); CHECK(At<char>(g_self, 0x14) == 0);
    Set(false, true); g_busy = false; g_free = false; RUN("ST_WASH_FLOOR_OUTOF gone output idle destroy:CARRY_SLOT_RIGHT_HAND ");
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00917bb0_TEST PASS\n");
    return 0;
}
