// Links the row's object: CAIStateGroupBase::DestroyItem. What the creature carries in the slot of this name is killed, then the slot is emptied; a creature that cannot carry is left alone.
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
extern "C" void __fastcall Row(void* self, int, const char** slot);
#pragma comment(linker, "/alternatename:@Row@12=?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z")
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
static char g_carrying[4], g_manager[4]; static void* g_item;
extern "C" void* __fastcall Manager() { return g_manager; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Manager@0")
extern "C" long __fastcall Index(const void* self, int, const char** name) { CHECK(self == g_manager); Log("index:%s", *name); return 33; }
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@Index@12")
extern "C" void* __fastcall Carried(const void* self, int, long slot) { CHECK(self == g_carrying && slot == 33); return g_item; }
#pragma comment(linker, "/alternatename:?GetThingInCarrySlot@CTCCarrying@@QBEPAVCThing@@J@Z=@Carried@12")
extern "C" void __fastcall Kill(void* self, int, bool now) { CHECK(self == g_other && now); Log("kill"); }
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
extern "C" void* __fastcall Remove(void* self, int, long slot, bool flag) { CHECK(self == g_carrying && slot == 33 && !flag); Log("remove"); return 0; }
#pragma comment(linker, "/alternatename:?RemoveThingInCarrySlot@CTCCarrying@@QAEPAVCThing@@J_N@Z=@Remove@16")
int main()
{
    const char* name = "HAND"; Group(); Component(g_thing, 0x46, g_carrying);
    g_item = g_other; Row(g_self, 0, &name); EXPECT("index:HAND kill remove "); g_item = 0; Row(g_self, 0, &name); EXPECT("index:HAND remove ");
    Component(g_thing, 0x46, 0); Row(g_self, 0, &name); EXPECT("");
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008fd1b0_TEST PASS\n");
    return 0;
}
