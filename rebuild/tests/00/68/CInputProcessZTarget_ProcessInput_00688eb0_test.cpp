// Links the row's object: CInputProcessZTarget::ProcessInput(event, processed input). Only with the toggled Z target: the button of the action 4A pressed takes the thing the creature (+28) aims at (component 8, slot 33) as target (+38) and starts the timer (+34) at 15;
// released, the target is given up when it is still the same and the timer runs (not -1).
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
extern "C" long __fastcall IsToggle(long self) { Say("IsToggle %s\n", Val(self)); return ((Reply(9)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsToggleZTarget@CGamePlayerInterface@@QBE_NXZ=@IsToggle@4")
extern "C" long __fastcall IsPressed(long self, int, long a1) { Say("IsPressed %s %s\n", Val(self), Val(a1)); return ((Reply(3)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsEventButtonPressed@CInputProcessGameBase@@IBE_NABVCInputEvent@@@Z=@IsPressed@12")
extern "C" long __fastcall IsAction(long self, int, long a1, long a2) { Say("IsAction %s %s %s\n", Val(self), Val(a1), Val(a2)); return ((Reply(4)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsEventGameAction@CInputProcessGameBase@@QBE_NW4EGameAction@@ABVCInputEvent@@@Z=@IsAction@16")
extern "C" long __fastcall IsReleased(long self, int, long a1) { Say("IsReleased %s %s\n", Val(self), Val(a1)); return ((Reply(4)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsEventButtonReleased@CInputProcessGameBase@@IBE_NABVCInputEvent@@@Z=@IsReleased@12")
extern "C" void __fastcall SetPerformed(long self) { Say("SetPerformed %s\n", Val(self)); }
#pragma comment(linker, "/alternatename:?SetAsPerformedEvent@CProcessedInput@@QAEXXZ=@SetPerformed@4")
extern "C" void __fastcall Deactivate(long self, int, long a1) { Say("Deactivate %s %s\n", Val(self), Val(a1)); }
#pragma comment(linker, "/alternatename:?DeactivateZTarget@CInputProcessZTarget@@AAEXAAVCProcessedInput@@@Z=@Deactivate@12")
static const void* g_aim[160];
extern "C" long __fastcall Targeted(long self) { Say("Targeted %s\n", Val(self)); return (long)(Reply(3) ? At(5 + Reply(4) / 3) : 0); }
extern "C" long __fastcall IsOther(Ptr* p, void* item) { Say("other: %s\n", Val((long)item)); return PtrGet(p) != item ? 0x5A5A01 : 0x5A5A00; }
extern "C" void __cdecl RealIsOther();
#pragma comment(linker, "/alternatename:_RealIsOther=??$?9$$CBVCThing@@@@YI_NABV?$CIntelligentPointer@$$CBVCThing@@@@PBVCBaseObject@@@Z")
static void __fastcall NoSlot() { std::printf("a slot that this row does not call\nFAIL\n"); std::exit(1); }
static void Tables()
{
    int i;
    for (i = 0; i < 160; ++i) g_aim[i] = NoSlot;
    g_aim[33] = Targeted;
}
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
static void Jump(void* from, void* to) { unsigned long old; Byte* p = (Byte*)from; VirtualProtect(p, 5, 0x40, &old); p[0] = 0xE9; *(long*)(p + 1) = (Byte*)to - p - 5; }
static void Patches()                                                                  // these stand in the row's object; the test puts a jump to its own at their start
{
    static bool done = false; if (done) return; done = true;
    Jump(RealIsOther, IsOther);
}
extern "C" void __fastcall Row(void* self, int, void* event, void* input);
#pragma comment(linker, "/alternatename:@Row@16=?ProcessInput@CInputProcessZTarget@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z")
static void Setup() { Byte* s = At(0); Patches(); Tables(); W(s, 0x24) = (long)At(1); W(s, 0x2c) = Any(8) ? (long)At(2) : 0; if (Any(8)) B(At(2), 0x91) &= ~1; Crowd(At(2), 8, Any(8) ? At(3) : 0); W(At(3), 0) = (long)g_aim; W(s, 0x3c) = Any(3) ? (long)At(5) : 0; if (!Any(3)) W(s, 0x34) = -1; }
static long Own() { Row(At(0), 0, At(8), At(9)); return 0; }
static long Told()
{
    Byte* s = At(0); long self = (long)s, event = (long)At(8), input = (long)At(9), aim; Ptr *who = (Ptr*)(s + 0x28), *target = (Ptr*)(s + 0x38); if (!(Byte)IsToggle(W(s, 0x24))) return 0;
    if ((Byte)IsPressed(self, 0, event) && (Byte)IsAction(self, 0, 0x4a, event)) { long thing = 0; if (PtrGet(who) && !(B(PtrGet(who), 0x91) & 1) && Get((Byte*)PtrGet(who), 8, &aim)) thing = Targeted(aim); Assign(target, (void*)thing); W(s, 0x34) = 15; SetPerformed(input); }
    if ((Byte)IsReleased(self, 0, event) && (Byte)IsAction(self, 0, 0x4a, event) && PtrGet(who) && !(B(PtrGet(who), 0x91) & 1) && Get((Byte*)PtrGet(who), 8, &aim) && !(Byte)IsOther(target, (void*)Targeted(aim)) && W(s, 0x34) != -1) { W(s, 0x34) = -1; Deactivate(self, 0, input); }
    return 0;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
enum { CASES = 250 }; static int g_seen = 0, g_least = 1 << 30;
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
    CHECK(g_seen > g_least);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00688eb0_TEST PASS\n");
    return 0;
}
