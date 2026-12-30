// Links the row's object: CTCNymph::StartFlyingAround(long). Once (+40): the effect INLIMBO, the place of DUMMY_CENTRE (or the nymph's own place) as start (+20) and goal (+10), the height over the ground (+1C), an old emitter killed, a new one kept (+41) and,
// when it lives, attached; then the time (+60, +64; -1: the definition's +4C in seconds) and two bits of the thing (+BC) are set, and with no time a new goal is picked and slot 28 of the thing called.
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
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StrMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrEnd@4")
static const void* g_def[160];
extern "C" void __fastcall Release(long self) { Say("Release %s\n", Val(self)); }
static void Drop(Byte* def) { if (def && --W(def, 4) == 0) Release((long)def); }
static void MakeDef(Byte* def, int refs) { W(def, 0) = (long)g_def; W(def, 4) = refs; }
extern "C" long __fastcall SubDef(void* self, int, long* to) { Say("definition of %s\n", Val((long)self)); if (!Reply(5)) return 0x5A5A00; *to = (long)At(10); ++W(At(10), 4); return 0x5A5A01; }
extern "C" void __cdecl RealSubDef();
#pragma comment(linker, "/alternatename:_RealSubDef=??$GetSubDef@VCSpecialEffectsDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSpecialEffectsDef@@@@@Z")
extern "C" long __fastcall EffectFrom(void* self, int, Str* name, long* to) { Say("effect '%s' of %s\n", name->Text, Val((long)self)); if (!Reply(5)) return 0x5A5A00; *to = 1000 + Reply(50); return 0x5A5A01; }
extern "C" void __cdecl RealEffectFrom();
#pragma comment(linker, "/alternatename:_RealEffectFrom=?GetEffectFromString@CSpecialEffectsDef@@QBE_NABVCCharString@@AAJ@Z")
extern "C" long __fastcall GetDummy(void* self, int, Str* name, long index, long flags, float* pos, float* right, float scale)      // a dummy object of a mesh: its place and its two directions
{
    int i; Say("dummy '%s' %ld %ld of %s, %g\n", name->Text, index, flags, Val((long)self), scale); for (i = 0; i < 3; ++i) pos[i] = Reply(200) * 0.5f - 50; for (i = 0; i < 6; ++i) right[i] = Reply(200) * 0.25f; return Reply(3) ? 0x5A5A01 : 0x5A5A00;
}
#pragma comment(linker, "/alternatename:?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z=@GetDummy@32")
static float g_pos[3], g_right[6];                                                     // for Told()
static int g_made;
extern "C" long __fastcall Create(long a0, float* a1, Byte a2) { Say("Create %s (%g %g %g) %d\n", Val(a0), a1[0], a1[1], a1[2], a2); return (long)(Reply(8) ? At(3 + g_made++ % 3) : 0); }
#pragma comment(linker, "/alternatename:?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z=@Create@12")
extern "C" void __fastcall AttachTo(long self, int, long a1, long a2, Str* a3, long a4, float a5) { Say("AttachTo %s %s %s '%s' %s %g\n", Val(self), Val(a1), Val(a2), a3->Text, Val(a4), a5); }
#pragma comment(linker, "/alternatename:?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z=@AttachTo@28")
static bool Lives(void* thing) { return thing && !(B(thing, 0x91) & 1); }
extern "C" long __fastcall GetPos(long self) { Say("GetPos %s\n", Val(self)); return (long)(self + 0x200); }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
extern "C" void __fastcall Kill(long self, int, Byte a1) { Say("Kill %s %d\n", Val(self), a1); }
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
extern "C" void __fastcall PickGoal(long self) { Say("PickGoal %s\n", Val(self)); }
#pragma comment(linker, "/alternatename:?PickNewTargetPos@CTCNymph@@IAEXXZ=@PickGoal@4")
static const void* g_thing[160];
extern "C" void __fastcall Slot28(long self, int, Byte a1) { Say("Slot28 %s %d\n", Val(self), a1); }
extern "C" long g_fps; long g_fps = 30;
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
static void __fastcall NoSlot() { std::printf("a slot that this row does not call\nFAIL\n"); std::exit(1); }
static void Tables()
{
    int i;
    for (i = 0; i < 160; ++i) g_def[i] = NoSlot;
    g_def[1] = Release;
    for (i = 0; i < 160; ++i) g_thing[i] = NoSlot;
    g_thing[28] = Slot28;
}
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
static void Jump(void* from, void* to) { unsigned long old; Byte* p = (Byte*)from; VirtualProtect(p, 5, 0x40, &old); p[0] = 0xE9; *(long*)(p + 1) = (Byte*)to - p - 5; }
static void Patches()                                                                  // these stand in the row's object; the test puts a jump to its own at their start
{
    static bool done = false; if (done) return; done = true;
    Jump(RealSubDef, SubDef);
    Jump(RealEffectFrom, EffectFrom);
}
extern "C" void __fastcall Row(void* self, int, long time);
#pragma comment(linker, "/alternatename:@Row@12=?StartFlyingAround@CTCNymph@@QAEXJ@Z")
static long g_time;
static void Setup()
{
    int i; Byte* s = At(0); Patches(); Tables(); if (Any(9)) B(s, 0x40) = 0; W(s, 4) = (long)At(1); W(At(1), 0) = (long)g_thing; W(At(1), 0x64) = (long)At(2); W(At(1), 0x70) = (long)At(6); MakeDef(At(6), 3); MakeDef(At(10), Any(2)); for (i = 0; i < 3; ++i) F(At(1), 0x200 + 4 * i) = Any(99) * 0.5f;
    W(s, 0xc) = (long)At(9); F(At(9), 0x4c) = Any(4) ? Any(40) * 0.27f : 0; g_time = Any(3) ? Any(3) * 11 : -1; W(s, 0x45) = Any(3) ? (long)At(7) : 0; if (Any(4)) B(At(7), 0x91) &= ~1; for (i = 3; i < 6; ++i) { Crowd(At(i), 0x4b, Any(6) ? At(8) : 0); if (Any(6)) B(At(i), 0x91) &= ~1; }
}
static long Own() { g_made = 0; Row(At(0), 0, g_time); return 0; }
static long Told()
{
    Byte *s = At(0), *thing = (Byte*)W(s, 4), *def = 0; long effect = 0, comp, made; Str name; bool ok; Ptr* kept = (Ptr*)(s + 0x41); g_made = 0; if (B(s, 0x40)) return 0;
    if ((Byte)SubDef((void*)W(thing, 0x70), 0, (long*)&def)) { StrMake(&name, 0, "INLIMBO", -1); EffectFrom(def, 0, &name, &effect); StrEnd(&name); }
    StrMake(&name, 0, "DUMMY_CENTRE", -1); ok = (Byte)GetDummy((void*)W(thing, 0x64), 0, &name, 0, 0, (float*)(s + 0x20), g_right, 1) != 0; StrEnd(&name); if (!ok) std::memcpy(s + 0x20, (void*)GetPos((long)thing), 12);
    std::memcpy(s + 0x10, s + 0x20, 12); { float* pos = (float*)GetPos((long)thing); F(s, 0x1c) = F(s, 0x28) - pos[2]; }
    if (PtrGet(kept) && Lives(PtrGet(kept))) { Kill((long)PtrGet(kept), 0, 1); Assign(kept, 0); }
    made = Create(effect, (float*)(s + 0x10), 1); Assign(kept, (void*)made);
    if (PtrGet(kept) && Lives(PtrGet(kept))) {
        comp = 0; Get((Byte*)PtrGet(kept), 0x4b, &comp); StrMake(&name, 0, "DUMMY_CENTRE", -1); AttachTo(comp, 0, (long)thing, 10, &name, 0, 0); StrEnd(&name); B(s, 0x40) = 1; W(s, 0x60) = W(s, 0x64) = g_time == -1 ? (long)(g_fps * F(W(s, 0xc), 0x4c)) : g_time; B(thing, 0xbc) &= 0xfa;
        if (!W(s, 0x60)) { PickGoal((long)s); Slot28((long)thing, 0, 0); }
    }
    B(s, 0x5b) = 1; Drop(def); return 0;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_Never")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=_Never")
#pragma comment(linker, "/alternatename:?find@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKJ@std@@U?$_Const_traits@U?$pair@$$CBKJ@std@@@2@@2@ABK@Z=_g_nothing")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nothing")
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
    std::printf("0080f5e0_TEST PASS\n");
    return 0;
}
