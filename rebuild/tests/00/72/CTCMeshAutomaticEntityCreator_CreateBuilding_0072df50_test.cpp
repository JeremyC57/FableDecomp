// Links the row's object: CTCMeshAutomaticEntityCreator::CreateBuilding(dummy name, definition name, appearance). As CreateObject 0072DDB0, for a building: its physics gets the dummy's directions (slot 32) and its own mesh bank index again (slots 93, 85); a definition or
// a living building that is missing sets the thing manager's error flag (+C8).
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
extern "C" long __fastcall GetDummy(void* self, int, Str* name, long index, long flags, float* pos, float* right, float scale)      // a dummy object of a mesh: its place and its two directions
{
    int i; Say("dummy '%s' %ld %ld of %s, %g\n", name->Text, index, flags, Val((long)self), scale); for (i = 0; i < 3; ++i) pos[i] = Reply(200) * 0.5f - 50; for (i = 0; i < 6; ++i) right[i] = Reply(200) * 0.25f; return Reply(3) ? 0x5A5A01 : 0x5A5A00;
}
#pragma comment(linker, "/alternatename:?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z=@GetDummy@32")
static float g_pos[3], g_right[6];                                                     // for Told()
static int g_count, g_made;
extern "C" long __fastcall GetCount(long self, int, Str* a1, float a2) { Say("GetCount %s '%s' %g\n", Val(self), a1->Text, a2); return (long)(Reply(9) ? g_count : 0); }
#pragma comment(linker, "/alternatename:?GetNoDummyObjects@CTCGraphicAppearance@NGraphicAppearance@@QBEJABVCCharString@@M@Z=@GetCount@16")
extern "C" long __fastcall GetMap(long self) { Say("GetMap %s\n", Val(self)); return (long)(At(2)); }
#pragma comment(linker, "/alternatename:?PeekWorldMap@CTCBase@@IBEABVCWorldMap@@XZ=@GetMap@4")
extern "C" long __fastcall IsInMap(long self, int, float* a1) { Say("IsInMap %s (%g %g %g)\n", Val(self), a1[0], a1[1], a1[2]); return ((Reply(4)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsPosInMap@CWorldMap@@QBE_NABVC3DVector@@@Z=@IsInMap@12")
extern "C" long __fastcall GetDefs(long self) { Say("GetDefs %s\n", Val(self)); return (long)(At(3)); }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefs@4")
extern "C" long __fastcall GetIndex(long self, int, Str* a1) { Say("GetIndex %s '%s'\n", Val(self), a1->Text); return (long)(Reply(4) * 100); }
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetIndex@12")
extern "C" void __fastcall SetScale(long self, int, float a1) { Say("SetScale %s %g\n", Val(self), a1); }
#pragma comment(linker, "/alternatename:?SetScale@CTCGraphicAppearance@NGraphicAppearance@@QAEXM@Z=@SetScale@12")
extern "C" long __fastcall AddTC(long self, int, Str* a1, Byte a2, long a3) { Say("AddTC %s '%s' %d %s\n", Val(self), a1->Text, a2, Val(a3)); return (long)(0); }
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
extern "C" void __fastcall SetCreator(long self, int, long a1) { Say("SetCreator %s %s\n", Val(self), Val(a1)); }
#pragma comment(linker, "/alternatename:?SetPCreator@CTCCreatedEntity@@QAEXABVCThing@@@Z=@SetCreator@12")
extern "C" void __fastcall AddToOwner(long self, int, long a1) { Say("AddToOwner %s %s\n", Val(self), Val(a1)); }
#pragma comment(linker, "/alternatename:?AddThingToOwnerTC@CTCMeshAutomaticEntityCreator@@AAEXAAVCThing@@@Z=@AddToOwner@12")
extern "C" long __fastcall Create(long index, float* pos, long player, Str* name) { long r = Reply(6) ? (long)At(6 + g_made++ % 3) : 0; Say("building %ld at %g %g %g, player %ld '%s'\n", index, pos[0], pos[1], pos[2], player, name->Text); return r; }
#pragma comment(linker, "/alternatename:?Create@CThingBuilding@@SIPAV1@JABVC3DVector@@JABVCCharString@@@Z=@Create@16")
extern "C" long __fastcall GetThings(long self) { Say("GetThings %s\n", Val(self)); return (long)(At(13)); }
#pragma comment(linker, "/alternatename:?GetThingManager@CTCBase@@IAEAAVCThingManager@@XZ=@GetThings@4")
extern "C" void __fastcall Turn(void* self, int, float* r) { Say("turn %s %g %g %g %g %g %g\n", Val((long)self), r[0], r[1], r[2], r[3], r[4], r[5]); }
static const void* g_physics[160];
extern "C" long __fastcall MeshInfo(long self) { Say("MeshInfo %s\n", Val(self)); return (long)(Reply(3) ? (*(unsigned short*)At(14) = (unsigned short)(40000 + Reply(9)), At(14)) : 0); }
extern "C" void __fastcall SetMesh(long self, int, long a1) { Say("SetMesh %s %s\n", Val(self), Val(a1)); }
static void __fastcall NoSlot() { std::printf("a slot that this row does not call\nFAIL\n"); std::exit(1); }
static void Tables()
{
    int i;
    for (i = 0; i < 160; ++i) g_physics[i] = NoSlot;
    g_physics[85] = SetMesh;
    g_physics[93] = MeshInfo;
}
extern "C" void __fastcall Row(void* self, int, Str* dummy, Str* def, void* appearance);
#pragma comment(linker, "/alternatename:@Row@20=?CreateBuilding@CTCMeshAutomaticEntityCreator@@AAEXABVCCharString@@0PAVCTCGraphicAppearance@NGraphicAppearance@@@Z")
static Str g_dummy = { "a dummy" }, g_def = { "a definition" };
static void Setup() { int i; Tables(); g_physics[32] = Turn; W(At(0), 4) = (long)At(1); W(At(1), 0x64) = (long)At(4); F(At(4), 0x34) = Any(2) ? 1.0f : Any(9) * 0.5f; g_count = Any(5); for (i = 6; i < 9; ++i) { Crowd(At(i), 0x32, At(i + 4)); W(At(i), 0x64) = (long)At(5) + 16 * i; W(At(i), 0x60) = (long)At(5) + 0x100 + 16 * i; W(W(At(i), 0x60), 0) = (long)g_physics; if (Any(5)) B(At(i), 0x91) &= ~1; } }
static long Own() { g_made = 0; Row(At(0), 0, &g_dummy, &g_def, At(9)); return 0; }
static long Told()
{
    long s = (long)At(0), i, index, comp, mesh; Byte* made; Str name; g_made = 0;
    for (i = 0; i < GetCount((long)At(9), 0, &g_dummy, 1); ++i) {
        GetDummy(At(9), 0, &g_dummy, i, 0, g_pos, g_right, 1); if (!(Byte)IsInMap(GetMap(s), 0, g_pos)) continue; made = 0;
        if ((index = GetIndex(GetDefs(s), 0, &g_def)) != 0) { StrMake(&name, 0, "", -1); made = (Byte*)Create(index, g_pos, -1, &name); StrEnd(&name); }
        if (!made || B(made, 0x91) & 1) { B(GetThings(s), 0xc8) = 1; continue; }
        float scale = F(W(W(s, 4), 0x64), 0x34); if (scale != 1) SetScale(W(made, 0x64), 0, scale); Turn((void*)W(made, 0x60), 0, g_right); mesh = MeshInfo(W(made, 0x60)); if (mesh) SetMesh(W(made, 0x60), 0, *(unsigned short*)mesh);
        B(made, 0x91) |= 2; StrMake(&name, 0, "CTCCreatedEntity", -1); AddTC((long)made, 0, &name, 0, 0); StrEnd(&name); Get(made, 0x32, &comp); SetCreator(comp, 0, W(s, 4)); AddToOwner(s, 0, (long)made);
    }
    return 0;
}
enum { CASES = 100 }; static int g_seen = 0, g_least = 1 << 30;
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
    std::printf("0072df50_TEST PASS\n");
    return 0;
}
