// Links the row's object: CAIStateGroup_TavernServer::IsRunnable(). A server with a jug goes on. Else its village (component 23 hex), its building (+34, taken over from the creature's +170 when empty, alive), a living bar
// (+1C, or a new one), a serving point (+40, or a new one) and a jug are needed; then both points are free again and the target (+14) is emptied.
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
extern "C" long __fastcall IsCarryingJug(long self) { Say("IsCarryingJug %s\n", Val(self)); return ((!Reply(8)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsCarryingJug@CAIStateGroup_TavernServer@@QAE_NXZ=@IsCarryingJug@4")
extern "C" long __fastcall GetVillage(long self) { Say("GetVillage %s\n", Val(self)); return (long)(Reply(8) ? At(6) : 0); }
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@GetVillage@4")
// IS_THING_ALIVE<CIntelligentPointer<CThingObject> >, the copy in the row's object: the pointer holds a thing and the thing is not dead (bit 0 of +91)
static bool IsAlive(Ptr* p) { return PtrGet(p) && !(B(PtrGet(p), 0x91) & 1); }
extern "C" long __fastcall GetBar(long self) { Say("GetBar %s\n", Val(self)); return ((Reply(6)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?GetBar@CAIStateGroup_TavernServer@@QAE_NXZ=@GetBar@4")
extern "C" long __fastcall GetServingPoint(long self) { Say("GetServingPoint %s\n", Val(self)); return ((Reply(6)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?GetServingPoint@CAIStateGroup_TavernServer@@QAE_NXZ=@GetServingPoint@4")
extern "C" void __fastcall FreeServingPoint(long self) { Say("FreeServingPoint %s\n", Val(self)); }
#pragma comment(linker, "/alternatename:?FreeServingPoint@CAIStateGroup_TavernServer@@QAEXXZ=@FreeServingPoint@4")
extern "C" long __fastcall GetJug(long self) { Say("GetJug %s\n", Val(self)); return ((Reply(6)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?GetJug@CAIStateGroup_TavernServer@@QAE_NXZ=@GetJug@4")
extern "C" void __fastcall FreeBarPoint(long self) { Say("FreeBarPoint %s\n", Val(self)); }
#pragma comment(linker, "/alternatename:?FreeBarPoint@CAIStateGroup_TavernServer@@QAEXXZ=@FreeBarPoint@4")
extern "C" Byte __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?IsRunnable@CAIStateGroup_TavernServer@@MAE_NXZ")
static void Setup() { Brain(); Crowd(At(2), 0x23, Any(9) ? At(3) : 0); W(At(0), 0x38) = Any(2) ? (long)At(5) : 0; W(At(2), 0x174) = Any(6) ? (long)At(4) : 0; if (Any(6)) B(At(4), 0x91) &= ~1; if (Any(6)) B(At(5), 0x91) &= ~1; W(At(0), 0x40) = Any(2) ? -1 : Any(9); W(At(0), 0x20) = Any(3) ? (long)At(7) : 0; if (Any(2)) B(At(7), 0x91) &= ~1; }
static long Own() { return Row(At(0)); }
static long Told()
{
    Byte* s = At(0); long member, village; Ptr* home = (Ptr*)(s + 0x34); if ((Byte)IsCarryingJug((long)s)) return 1; if (!Get(Me(), 0x23, &member)) return 0;
    village = GetVillage(member); if (!PtrGet(home)) Assign(home, PtrGet((Ptr*)(Me() + 0x170))); if (!PtrGet(home) || B(PtrGet(home), 0x91) & 1 || !village) return 0;
    if (!IsAlive((Ptr*)(s + 0x1c)) && !(Byte)GetBar((long)s)) return 0; if (W(s, 0x40) == -1 && !(Byte)GetServingPoint((long)s)) return 0;
    FreeServingPoint((long)s); if (!(Byte)GetJug((long)s)) return 0; FreeBarPoint((long)s); Assign(s + 0x14, 0); return 1;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingBuilding@@@@UAEPAXI@Z=_Never")
enum { CASES = 200 }; static int g_seen = 0, g_least = 1 << 30;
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
    std::printf("00967650_TEST PASS\n");
    return 0;
}
