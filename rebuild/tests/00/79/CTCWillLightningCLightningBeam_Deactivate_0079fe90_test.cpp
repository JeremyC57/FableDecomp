// Links the row's object: CTCWillLightning::CLightningBeam::Deactivate(player). A beam in state 1, 2 or 3 (+0) takes its start place (+28) over to its end (+34), tells every branch (list +4C, counted pointers) the same, takes the time +44 over to +48
// and goes to state 6 or 4 when it has branches, else to 5; then the end sound plays on the thing it hits (+14) or, when that is gone and the flag +50 is clear, on the player at the start place.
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
// CCharString: the test keeps the letters themselves
struct Str { const char* Text; };
extern "C" Str* __fastcall StrMake(Str* s, int, const char* text, long length) { if (g_temps < 256) g_temp[g_temps++] = s; ++g_live; s->Text = text; Say("string %s '%s' %ld\n", Val((long)s), text, length); return s; }
extern "C" void __fastcall StrEnd(Str* s) { int i; Say("end string %s '%s'\n", Val((long)s), s->Text); for (i = g_temps; i-- > 0;) if (g_temp[i] == s) { g_temp[i] = 0; break; } --g_live; s->Text = "gone"; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrEnd@4")
void __cdecl operator delete(void* p) { Say("delete %s\n", Val((long)p)); }
extern "C" void __fastcall Freed(void* p) { Say("free %s\n", Val((long)p)); }
extern "C" long g_strings[4]; long g_strings[4];
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_strings")
extern "C" Str* __fastcall GetString(void* self, int, Str* to, long index) { Say("string %ld%s\n", index, self == g_strings ? "" : " of another table"); return StrMake(to, 0, "from the table", index); }
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@GetString@16")
extern "C" long __fastcall PlayAttached(long self, int, Str* a1, Byte a2, long a3, long a4, long a5) { Say("PlayAttached %s '%s' %d %s %s %s\n", Val(self), a1->Text, a2, Val(a3), Val(a4), Val(a5)); return (long)(0); }
#pragma comment(linker, "/alternatename:?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z=@PlayAttached@28")
extern "C" long __fastcall PlayUnattached(long self, int, Str* a1, float* a2, Byte a3, Byte a4) { Say("PlayUnattached %s '%s' (%g %g %g) %d %d\n", Val(self), a1->Text, a2[0], a2[1], a2[2], a3, a4); return (long)(0); }
#pragma comment(linker, "/alternatename:?PlayUnattachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@ABVC3DVector@@_N2@Z=@PlayUnattached@24")
extern "C" void __fastcall Row(void* self, int, Ptr player);
#pragma comment(linker, "/alternatename:@Row@16=?Deactivate@CLightningBeam@CTCWillLightning@@QAEXV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z")
static Ptr g_player;
static void Beam(Byte* b) { W(b, 0) = Any(6) ? 1 + Any(3) : Any(6); W(b, 0x18) = Any(3) ? (long)At(6) : 0; W(b, 0x74) = (long)At(8); if (Any(2)) B(b, 0x50) = 0; }
static void Setup()
{
    Byte* s = At(0); int i, n = Any(3); Beam(s); W(s, 0x4c) = (long)At(1); W(At(1), 0) = (long)At(1); W(At(8), 0x11c) = Any(99); g_player.Item = Any(9) ? At(7) : 0;
    for (i = 6; i < 8; ++i) { Crowd(At(i), 0x10, Any(6) ? At(9) : 0); if (Any(3)) B(At(i), 0x91) &= ~1; }
    for (i = 0; i < n; ++i) {
        Byte *e = At(1) + 0x20 * (i + 1), *b = At(3) + 0x100 * i, *c = At(2) + 0x20 * i; W(e, 0) = W(At(1), 0); W(At(1), 0) = (long)e; W(e, 8) = (long)b; W(e, 0xc) = Any(3) ? (long)c : 0; W(c, 0) = Any(3); W(c, 4) = (long)Freed; W(c, 8) = (long)(At(4) + 0x20 * i);
        Beam(b); W(b, 0x4c) = (long)(At(5) + 0x40 * i); W(W(b, 0x4c), 0) = W(b, 0x4c); if (Any(2)) { W(W(b, 0x4c), 0) = W(b, 0x4c) + 0x20; W(W(b, 0x4c) + 0x20, 0) = W(b, 0x4c); W(W(b, 0x4c) + 0x28, 0) = (long)At(10); W(W(b, 0x4c) + 0x2c, 0) = 0; W(At(10), 0) = 0; }
    }
}
static long Own() { ++g_live; Row(At(0), 0, g_player); return 0; }
static void Tell(Byte* s, Ptr* player)
{
    Byte *e, *thing; long state = W(s, 0), comp; Ptr t; Str name; Byte* end = (Byte*)W(s, 0x4c); if (state != 1 && state != 2 && state != 3) { PtrEnd(player); return; }
    std::memcpy(s + 0x34, s + 0x28, 12);
    for (e = (Byte*)W(end, 0); e != end; e = (Byte*)W(e, 0)) { long *count = (long*)W(e, 0xc), beam = W(e, 8); if (count) ++*count; PtrMake(&t); PtrSet(&t, 0, PtrGet(player)); Tell((Byte*)beam, &t); if (count && --*count == 0) { Freed((void*)count[2]); operator delete(count); } }
    W(s, 0x48) = W(s, 0x44); if (state != 2 && (Byte*)W(end, 0) != end) { W(s, 0) = state == 1 ? 6 : 4; PtrEnd(player); return; }
    W(s, 0) = 5;
    if (PtrGet((Ptr*)(s + 0x14)) && !(B(PtrGet((Ptr*)(s + 0x14)), 0x91) & 1)) {
        thing = (Byte*)PtrGet((Ptr*)(s + 0x14)); if (Get(thing, 0x10, &comp)) { GetString(g_strings, 0, &name, W(W(s, 0x74), 0x11c)); PlayAttached(comp, 0, &name, 1, 0, 0, -1); StrEnd(&name); }
    } else if (PtrGet(player) && !(B(PtrGet(player), 0x91) & 1) && !B(s, 0x50)) {
        thing = (Byte*)PtrGet(player); if (Get(thing, 0x10, &comp)) { GetString(g_strings, 0, &name, W(W(s, 0x74), 0x11c)); PlayUnattached(comp, 0, &name, (float*)(s + 0x28), 0, 0); StrEnd(&name); }
    }
    PtrEnd(player);
}
static long Told() { Ptr player = g_player; ++g_live; Tell(At(0), &player); return 0; }
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Never")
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
    std::printf("0079fe90_TEST PASS\n");
    return 0;
}
