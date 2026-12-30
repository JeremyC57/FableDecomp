// Links the row's object: CCreatureAction_CastWillLightningSpell::Initialise(). The base's part, then a new CTCWillLightning on the creature (+8) in place of an old one (94 hex); a creature of kind 1 (+10) gives it its cast data (+114, +118) and the
// override target (+A8) when that lives; the action's target (+2C) goes into its pointer at +11 when it lives.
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
// CCharString: the test keeps the letters themselves
struct Str { const char* Text; };
extern "C" Str* __fastcall StrMake(Str* s, int, const char* text, long length) { if (g_temps < 256) g_temp[g_temps++] = s; ++g_live; s->Text = text; Say("string %s '%s' %ld\n", Val((long)s), text, length); return s; }
extern "C" void __fastcall StrEnd(Str* s) { int i; Say("end string %s '%s'\n", Val((long)s), s->Text); for (i = g_temps; i-- > 0;) if (g_temp[i] == s) { g_temp[i] = 0; break; } --g_live; s->Text = "gone"; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StrMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrEnd@4")
extern "C" void __fastcall BaseInitialise(long self) { Say("BaseInitialise %s\n", Val(self)); }
#pragma comment(linker, "/alternatename:?Initialise@CCombatActionBase@@UAEXXZ=@BaseInitialise@4")
extern "C" void __fastcall RemoveTC(long self, int, long a1) { Say("RemoveTC %s %s\n", Val(self), Val(a1)); }
#pragma comment(linker, "/alternatename:?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z=@RemoveTC@12")
extern "C" long __fastcall AddTC(long self, int, Str* a1, Byte a2, long a3) { Say("AddTC %s '%s' %d %s\n", Val(self), a1->Text, a2, Val(a3)); return (long)(At(6)); }
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
extern "C" void __fastcall SetAICasting(long self, int, long a1) { Say("SetAICasting %s %s\n", Val(self), Val(a1)); }
#pragma comment(linker, "/alternatename:?SetAICasting@CTCWillLightning@@QAEXJ@Z=@SetAICasting@12")
extern "C" void __fastcall SetCastTime(long self, int, float a1) { Say("SetCastTime %s %g\n", Val(self), a1); }
#pragma comment(linker, "/alternatename:?SetTimeToCastLightning@CTCWillLightning@@QAEXM@Z=@SetCastTime@12")
extern "C" void __fastcall SetOverride(long self, int, long a1) { Say("SetOverride %s %s\n", Val(self), Val(a1)); }
#pragma comment(linker, "/alternatename:?SetTargetOverride@CTCWillLightning@@QAEXAAVCThing@@@Z=@SetOverride@12")
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?Initialise@CCreatureAction_CastWillLightningSpell@@UAEXXZ")
static void Setup() { Byte* s = At(0); W(s, 0xc) = (long)At(1); W(s, 0xac) = Any(5) ? (long)At(2) : 0; W(s, 0x30) = Any(5) ? (long)At(3) : 0; if (Any(3)) B(At(1), 0x10) = 1; if (Any(5)) B(At(2), 0x91) &= ~1; if (Any(5)) B(At(3), 0x91) &= ~1; W(s, 0x114) = Any(999); F(s, 0x118) = Any(99) * 0.5f; }
static long Own() { Row(At(0)); return 0; }
static long Told()
{
    Byte* s = At(0); Str name; Ptr target, *who = (Ptr*)(s + 8), *over = (Ptr*)(s + 0xa8); long bolt; BaseInitialise((long)s); RemoveTC((long)PtrGet(who), 0, 0x94); StrMake(&name, 0, "CTCWillLightning", -1); bolt = AddTC((long)PtrGet(who), 0, &name, 1, 0); StrEnd(&name);
    if (B(PtrGet(who), 0x10) == 1) { SetAICasting(bolt, 0, W(s, 0x114)); SetCastTime(bolt, 0, F(s, 0x118)); if (PtrGet(over) && !(B(PtrGet(over), 0x91) & 1)) SetOverride(bolt, 0, (long)PtrGet(over)); }
    PtrMake(&target); PtrSet(&target, 0, PtrGet((Ptr*)(s + 0x2c)));
    if (PtrGet(&target) && !(B(PtrGet(&target), 0x91) & 1)) { Ptr t; PtrMake(&t); PtrSet(&t, 0, PtrGet(&target)); PtrSet((Ptr*)(bolt + 0x11), 0, PtrGet(&t)); PtrEnd(&t); }
    PtrEnd(&target); return 0;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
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
    CHECK(g_seen > g_least);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008b9c90_TEST PASS\n");
    return 0;
}
