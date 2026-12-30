// Links the row's object: CAIStateGroup_HoverHornetQueen::IsRunnable(). The best enemy of the targeting component (8, slot 29) or else the player's creature becomes the enemy (+14) and is registered with the
// queen in the world's combat manager (+4C); then the arena is set up.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
typedef unsigned char Byte;
enum { ROOM = 0x4000, STEP = 0x400 };
static double g_align[ROOM / 8]; static Byte* const g_mem = (Byte*)g_align;       // every object of the test, STEP bytes each; both tellings start from the same bytes
static Byte g_first[ROOM], g_after[ROOM];
static char g_logs[2][20000], *g_log = g_logs[0]; static int g_said = 0, g_temps = 0, g_live = 0; static void* g_temp[256];
static unsigned long g_random = 1, g_replies = 1;
static int Any(int n) { g_random = g_random * 1103515245 + 12345; return (int)((g_random >> 16) % (unsigned)n); }          // the state of a case
static int Reply(int n) { g_replies = g_replies * 1103515245 + 12345; return (int)((g_replies >> 16) % (unsigned)n); }     // the answers of the functions the row calls
static Byte* At(int object) { return g_mem + object * STEP; }
#define W(p, at) (*(long*)((Byte*)(p) + (at)))
#define B(p, at) (*((Byte*)(p) + (at)))
#define F(p, at) (*(float*)((Byte*)(p) + (at)))
static const char* Val(long v)                                                     // a place in an object, a live temporary, or the number itself
{
    static char text[8][32]; static int k = 0; char* t = text[k++ % 8]; Byte* p = (Byte*)v; int i;
    for (i = g_temps; i-- > 0;) if (g_temp[i] == p) { std::sprintf(t, "temporary %d", i); return t; }
    if (p >= g_mem && p < g_mem + ROOM) std::sprintf(t, "object %d+%x", (p - g_mem) / STEP, (p - g_mem) % STEP); else if (v > -0x10000 && v < 0x20000) std::sprintf(t, "%ld", v); else if ((unsigned long)v >= 0x02000000) std::sprintf(t, "%lx", v); else std::strcpy(t, "elsewhere");   // small addresses: stack and program
    return t;
}
static void Say(const char* form, ...) { va_list v; va_start(v, form); if (g_said < 19000) g_said += std::vsprintf(g_log + g_said, form, v); va_end(v); }
// CBaseIntelligentPointer: its four functions; the test keeps the item itself at +4
struct Ptr { const void* Table; void* Item; };
extern "C" void __fastcall PtrMake(Ptr* p) { if (g_temps < 256) g_temp[g_temps++] = p; ++g_live; p->Table = 0; p->Item = (void*)0x5A5A5A5A; Say("make %s\n", Val((long)p)); }
extern "C" void __fastcall PtrSet(Ptr* p, int, void* item) { Say("set %s to %s\n", Val((long)p), Val((long)item)); if (g_log == g_logs[0] && !p->Table) Say("the temporary has no table\n"); p->Item = item; }
extern "C" void* __fastcall PtrGet(const Ptr* p) { Say("get %s\n", Val((long)p)); return p->Item; }
extern "C" void __fastcall PtrEnd(Ptr* p) { int i; Say("end %s\n", Val((long)p)); for (i = g_temps; i-- > 0;) if (g_temp[i] == p) { g_temp[i] = 0; break; } --g_live; p->Item = (void*)0x5A5A5A5A; }
extern "C" Ptr* __fastcall PtrFrom(Ptr* p, int, void* item) { PtrMake(p); p->Table = p; PtrSet(p, 0, item); return p; }      // the constructor from an item
static void PtrGone(Ptr* p)                                                         // a pointer that came by value: the function that got it ends it
{
    int i, at = -1; for (i = 0; i < g_temps; ++i) if (g_temp[i] == p) at = i;
    if (at < 0) for (i = 0; i < g_temps; ++i) if (g_temp[i] && ((Ptr*)g_temp[i])->Item == p->Item) at = i;
    PtrEnd(at < 0 ? p : (Ptr*)g_temp[at]);
}
static Ptr Copy(void* item, Ptr* t) { PtrMake(t); PtrSet(t, 0, item); return *t; }        // a pointer made for a parameter
static void Assign(void* member, void* item) { Ptr t; PtrMake(&t); PtrSet(&t, 0, item); PtrSet((Ptr*)member, 0, PtrGet(&t)); PtrEnd(&t); }      // member = item
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PtrMake@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@PtrSet@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PtrGet@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PtrEnd@4")
// the components of a thing: bit set at +20, sorted table {type, component} from +44 to +48
enum { FIND_TOLD = 0 };                                                             // 1: the search is a function outside the row's object and writes its line
struct Entry { long Type; void* Component; };
extern "C" Entry* __fastcall Find(Entry** map, int, const long* type) { Entry* e = map[0]; if (FIND_TOLD) Say("find %s in %s\n", Val(*type), Val((long)map)); while (e != map[1] && e->Type < *type) ++e; return e; }
static void NoComponents(Byte* thing) { std::memset(thing + 0x20, 0, 0x24); W(thing, 0x44) = W(thing, 0x48) = (long)(thing + 0x380); }
static void Component(Byte* thing, long type, void* component)
{
    Entry* e = (Entry*)W(thing, 0x48); e[1] = e[0]; while (e != (Entry*)W(thing, 0x44) && e[-1].Type > type) { *e = e[-1]; --e; } e->Type = type; e->Component = component; W(thing, 0x48) += 8; W(thing, 0x20 + type / 32 * 4) |= 1 << type % 32;
}
static bool Get(Byte* thing, long type, void* to)
{
    if (!(W(thing, 0x20 + type / 32 * 4) & 1 << type % 32)) return false;
    Entry* e = Find((Entry**)(thing + 0x44), 0, &type); if (e == (Entry*)W(thing, 0x48) || type < e->Type) e = (Entry*)W(thing, 0x48); *(void**)to = e->Component; return true;
}
static void Lost(Byte* thing, long type, void* component)                                 // the bit is set, the table has no entry of the type (a neighbour stands there): the search answers with the place behind the last entry
{
    if (Any(2)) Component(thing, type + 1 + Any(3), At(15)); W(thing, 0x20 + type / 32 * 4) |= 1 << type % 32; Entry* e = (Entry*)W(thing, 0x48); e->Type = Any(200); e->Component = component;
}
static bool Crowd(Byte* thing, long wanted, void* component)                              // some components, the wanted one among them when it is given (now and then only its bit: true)
{
    bool lost = component && !Any(5);
    int i; NoComponents(thing); for (i = 0; i < 6; ++i) { long type = i * 45 + Any(45); if (type != wanted && Any(3)) Component(thing, type, At(15)); } if (lost) Lost(thing, wanted, component); else if (component) Component(thing, wanted, component); return lost;
}
static void Brain() { W(At(0), 4) = (long)At(1); W(At(1), 0x18) = (long)At(2); }          // the state group, its brain (+4), the creature (+18)
static Byte* Me() { return (Byte*)W(W(At(0), 4), 0x18); }
extern "C" long __fastcall GetPlayers(long self) { Say("GetPlayers %s\n", Val(self)); return (long)(At(12)); }
#pragma comment(linker, "/alternatename:?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ=@GetPlayers@4")
extern "C" long __fastcall GetMainPlayer(long self) { Say("GetMainPlayer %s\n", Val(self)); return (long)(At(13)); }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@4")
extern "C" long __fastcall GetHero(long self) { Say("GetHero %s\n", Val(self)); return (long)(Reply(5) ? At(14) : 0); }
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetHero@4")
static Byte* Hero() { return (Byte*)GetHero(GetMainPlayer(GetPlayers((long)At(0)))); }
static const void* g_aim[160];
extern "C" long __fastcall BestEnemy(long self) { Say("BestEnemy %s\n", Val(self)); return (long)(Reply(2) ? At(5) : 0); }
extern "C" long __fastcall GetWorld(long self) { Say("GetWorld %s\n", Val(self)); return (long)(At(6)); }
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
extern "C" void __fastcall Register(long self, int, long a1, long a2, Byte a3) { Say("Register %s %s %s %d\n", Val(self), Val(a1), Val(a2), a3); }
#pragma comment(linker, "/alternatename:?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z=@Register@20")
extern "C" void __fastcall SetupArena(long self) { Say("SetupArena %s\n", Val(self)); }
#pragma comment(linker, "/alternatename:?SetupArena@CAIStateGroup_HoverHornetQueen@@IAEXXZ=@SetupArena@4")
static void __fastcall NoSlot() { std::printf("a slot that this row does not call\nFAIL\n"); std::exit(1); }
static void Tables()
{
    int i;
    for (i = 0; i < 160; ++i) g_aim[i] = NoSlot;
    g_aim[29] = BestEnemy;
}
extern "C" Byte __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?IsRunnable@CAIStateGroup_HoverHornetQueen@@UAE_NXZ")
static void Setup() { Tables(); Brain(); Crowd(At(2), 8, At(3)); W(At(3), 0) = (long)g_aim; W(At(6), 0x4c) = (long)At(7); }
static long Own() { return Row(At(0)); }
static long Told()
{
    long aim, enemy, me, war; Get(Me(), 8, &aim); enemy = BestEnemy(aim); if (!enemy && !(enemy = (long)Hero())) return 0; Assign(At(0) + 0x14, (void*)enemy);
    me = (long)Me(); war = W(GetWorld((long)At(0)), 0x4c); Register(war, 0, me, (long)PtrGet((Ptr*)(At(0) + 0x14)), 1); SetupArena((long)At(0)); return 1;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Never")
enum { CASES = 80 }; static int g_seen = 0, g_least = 1 << 30;
static Byte g_dirt; static void Dirt(int fill) { Byte room[0x800]; std::memset(room, fill, sizeof room); g_dirt = room[fill]; }      // a pattern on the stack below, where the row's frame will stand
int main()
{
    int seed, i, answers[4] = { 0, 0, 0, 0 };
    for (seed = 1; seed <= CASES; ++seed) {
        g_random = seed * 0x9E3779B1u; for (i = 0; i < ROOM; ++i) g_mem[i] = (Byte)(Any(255) + 1);
        Setup(); std::memcpy(g_first, g_mem, ROOM); long result[2]; int live[2], said[2];
        for (i = 0; i < 2; ++i) {
            std::memcpy(g_mem, g_first, ROOM); g_log = g_logs[i]; g_said = g_temps = g_live = 0; g_log[0] = 0; g_replies = seed * 0x85EBCA6Bu;
            if (i) result[1] = Told(); else { Dirt(seed % 2 ? 0x5A : 0xC3); __try { result[0] = Own(); } __except (1) { std::printf("case %d: the row crashed\nFAIL\n", seed); return 1; } std::memcpy(g_after, g_mem, ROOM); }
            live[i] = g_live; said[i] = g_said;
        }
        if (std::strcmp(g_logs[0], g_logs[1]) || said[0] != said[1]) { std::printf("case %d: other calls\n-- row\n%s-- told\n%s", seed, g_logs[0], g_logs[1]); ++g_bad; }
        for (i = 0; i < ROOM; ++i) if (g_after[i] != g_mem[i]) { std::printf("case %d: object %d+%x other byte\n", seed, i / STEP, i % STEP); ++g_bad; break; }
        if (result[0] != result[1] || live[0] != live[1]) { std::printf("case %d: answer %ld, wanted %ld; live pointers %d, wanted %d\n", seed, result[0], result[1], live[0], live[1]); ++g_bad; }
        if (g_bad) break; ++answers[result[1] & 3]; if (g_seen < g_said) g_seen = g_said; if (g_least > g_said) g_least = g_said;
    }
    CHECK(answers[1] > 1 && answers[0] > 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0095b5a0_TEST PASS\n");
    return 0;
}
