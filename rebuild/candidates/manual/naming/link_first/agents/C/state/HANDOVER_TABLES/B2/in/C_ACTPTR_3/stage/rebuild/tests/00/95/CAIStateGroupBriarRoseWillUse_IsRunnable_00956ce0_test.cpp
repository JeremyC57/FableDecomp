// Behaviour test for 0x00956CE0: CAIStateGroup_BriarRoseWillUse::IsRunnable() -- true when the next frame for a spell has come and the targeting component has a living enemy, which becomes PEnemy
// It links the row's own object. Expected from the code of Fable.exe: from NextWillUseFrame on, the living enemy that the targeting component of the creature names becomes PEnemy, and the answer is true.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* group);
#pragma comment(linker, "/alternatename:@Function@4=?IsRunnable@CAIStateGroup_BriarRoseWillUse@@UAE_NXZ")
// Pointers to things: here the pointer holds the thing itself. Temporary ones are counted, and each has to carry the right class table when it is filled.
struct Pointer { void** Table; void* Item; }; static int g_temporary; static Pointer* g_last;
extern "C" void* PointerTable[];
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void* __fastcall PointerCreated(Pointer* p) { ++g_temporary; g_last = p; p->Table = 0; p->Item = 0; return p; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCreated@4")
extern "C" void __fastcall PointerDestroyed(Pointer* p) { --g_temporary; CHECK(p == g_last); p->Item = (void*)0xDDDDDDDD; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroyed@4")
extern "C" void* __fastcall GetPItem(const Pointer* p) { return p->Item; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
extern "C" void __fastcall SetPItem(Pointer* p, void*, void* item) { if (p == g_last && g_temporary) CHECK(p->Table == PointerTable); p->Item = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
// A thing: the bits of its components at +0x20, the sorted list of them at +0x44, the flag of the dead at +0x91.
struct Entry { long type; void* component; };
struct Thing { char Head[0x20]; unsigned long Bits[9]; Entry* First; Entry* Last; char Rest[0x400 - 0x4C]; Entry Entries[8]; };
static void Clear(Thing& thing) { memset(&thing, 0, sizeof thing); thing.First = thing.Last = thing.Entries; }
static void Add(Thing& thing, long type, void* component) { thing.Bits[type >> 5] |= 1UL << (type & 31); Entry* e = thing.Last++; for (; e > thing.First && e[-1].type > type; --e) *e = e[-1]; e->type = type; e->component = component; }
static void Kill(Thing& thing) { At<char>(&thing, 0x91) |= 1; }
static void __fastcall Wrong(void*) { CHECK(false); }
static char g_group[0x20], g_brain[0x20], g_world[4]; static Thing g_creature, g_enemy; static long g_frame;
extern "C" void* __fastcall GetWorld(void* group) { Log("world"); CHECK(group == g_group); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
extern "C" long __cdecl GetFrame() { Log("frame"); return g_frame; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=_GetFrame")
static void* g_table[50]; static void* g_targeting[1] = { g_table }; static bool g_found;
static void* __fastcall GetBestEnemy(void* targeting) { Log("enemy"); CHECK(targeting == g_targeting); return g_found ? &g_enemy : 0; }
int main()
{
    for (int i = 0; i < 50; ++i) g_table[i] = (void*)Wrong; g_table[29] = (void*)GetBestEnemy;
    for (int k = 0; k < 24; ++k) {
        long wait = k % 3 - 1; bool targeting = (k / 3 & 1) != 0, dead = (k / 6 & 1) != 0; g_found = (k / 12 & 1) != 0;
        memset(g_group, 0xAB, sizeof g_group); At<void*>(g_group, 4) = g_brain; At<void*>(g_brain, 0x18) = &g_creature; At<long>(g_group, 0x1C) = 100; g_frame = 100 - wait; At<void*>(g_group, 0x18) = g_world;
        Clear(g_creature); Clear(g_enemy); Add(g_creature, 7, 0); if (targeting) Add(g_creature, 8, g_targeting); Add(g_creature, 9, 0); if (dead) Kill(g_enemy);
        bool late = wait <= 0, want = late && targeting && g_found && !dead;
        CHECK(Function(g_group) == want); EXPECT(late && targeting ? "world frame enemy " : "world frame "); CHECK(g_temporary == 0);
        CHECK(At<void*>(g_group, 0x18) == (want ? (void*)&g_enemy : g_world) && At<long>(g_group, 0x1C) == 100 && At<unsigned long>(g_group, 0x14) == 0xABABABAB);
    }
    printf(g_fails ? "00956ce0_TEST FAIL\n" : "00956ce0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
