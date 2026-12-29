// Links the row's object: CAIStateGroup_WorkHammerAnvil::OnReplace. The action point (+0x44) taken (+0x14) at a living anvil (+0x15) is given back; then the action ends, both hands are emptied and the hero can push the creature again.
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
#pragma comment(linker, "/alternatename:@Row@4=?OnReplace@CAIStateGroup_WorkHammerAnvil@@MAEXXZ")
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
extern "C" void* __fastcall Item(const void* self) { return At<void*>(self, 4); }       // the object that an intelligent pointer holds
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
static int g_strings = 0;                                             // how many strings live; a string of this test holds the pointer to its text
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall FreeString(const char** self) { --g_strings; *self = "freed"; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
extern "C" void __fastcall Destroy(void* self, int, const char** slot) { CHECK(self == g_self); Log("destroy:%s", *slot); }
#pragma comment(linker, "/alternatename:?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z=@Destroy@12")
static char g_points[4];
extern "C" void __fastcall Free(void* self, int, long index) { CHECK(self == g_points); Log("free%d", index); }
#pragma comment(linker, "/alternatename:?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z=@Free@12")
extern "C" void __fastcall Finish(void* self) { CHECK(self == g_thing); Log("finish"); }
#pragma comment(linker, "/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=@Finish@4")
extern "C" void __fastcall Pushable(void* self, int, bool value) { CHECK(self == g_self && value); Log("pushable"); }
#pragma comment(linker, "/alternatename:?SetPushableByHero@CAIStateGroupBase@@IAEX_N@Z=@Pushable@12")
static void Set() { Group(); At<void*>(g_self, 0x15 + 4) = g_other; At<char>(g_self, 0x14) = 1; At<long>(g_self, 0x44) = 7; At<char>(g_other, 0x91) = ~1; Component(g_other, 0x2D, g_points); }
#define REST "finish destroy:CARRY_SLOT_RIGHT_HAND destroy:CARRY_SLOT_LEFT_HAND pushable "
int main()
{
    Set(); Row(g_self); EXPECT("free7 " REST); CHECK(g_strings == 0); Set(); At<char>(g_self, 0x14) = 0; Row(g_self); EXPECT(REST); Set(); At<void*>(g_self, 0x19) = 0; Row(g_self); EXPECT(REST);
    Set(); At<char>(g_other, 0x91) = 1; Row(g_self); EXPECT(REST); Set(); Component(g_other, 0x2D, 0); Row(g_self); EXPECT(REST); CHECK(g_strings == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00944db0_TEST PASS\n");
    return 0;
}
