// Links the row's object: NCreatureMode::CModeStrafe::GetBestFrameInAimingAnim(float&). The place of WEAPON_FOCUS_01 and the way the creature aims (to the targeting component's place when it has a valid target and is not aiming in first person, else the camera's; else what the
// physics' slot 70 gives) make the angle to the height axis; as part of a whole turn, within 1/90 and 0.41944, it is made a place in the animation of +3C frames, within 0 and 1. No answer for no direction.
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
#include <cmath>
extern "C" void* g_game[2]; void* g_game[2];
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
extern "C" float g_nothing_much; float g_nothing_much = 0.0001f;
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_nothing_much")
static void Some(float* v) { int i; for (i = 0; i < 3; ++i) v[i] = (Reply(41) - 20) * 0.25f; if (!Reply(5)) { v[0] = v[1] = 0; if (Reply(2)) v[2] = 0; } }
extern "C" void __fastcall PhysicsWay(void* self, int, float* v) { Some(v); Say("way of %s: %g %g %g\n", Val((long)self), v[0], v[1], v[2]); }
extern "C" long __fastcall AimPlace(void* self, int, float* v, float a) { Some(v); Say("place of %s, %g: %g %g %g\n", Val((long)self), a, v[0], v[1], v[2]); return Reply(6) ? 0x5A5A01 : 0x5A5A00; }
extern "C" void __fastcall Camera(void* self, int, void** to) { Say("camera %s\n", Val((long)self)); *to = At(9); }
static const void* g_aim[160];
extern "C" long __fastcall Targeted(long self) { Say("Targeted %s\n", Val(self)); return (long)(Reply(8) ? At(5) : 0); }
extern "C" long __fastcall IsValid(long a0, long a1, float a2) { Say("IsValid %s %s %g\n", Val(a0), Val(a1), a2); return ((Reply(5)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsValidRangedWeaponTargetForShooter@NCreatureMode@@YI_NABVCThing@@0M@Z=@IsValid@12")
extern "C" long __fastcall GetPlayer(long self) { Say("GetPlayer %s\n", Val(self)); return (long)(At(6)); }
#pragma comment(linker, "/alternatename:?GetPlayer@CThing@@QAEAAVCPlayer@@XZ=@GetPlayer@4")
extern "C" long __fastcall IsFirstPerson(long self) { Say("IsFirstPerson %s\n", Val(self)); return ((!Reply(5)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsFirstPersonTargeting@CPlayer@@QBE_NXZ=@IsFirstPerson@4")
static void __fastcall NoSlot() { std::printf("a slot that this row does not call\nFAIL\n"); std::exit(1); }
static void Tables()
{
    int i;
    for (i = 0; i < 160; ++i) g_aim[i] = NoSlot;
    g_aim[33] = Targeted;
}
static const void* g_physics[160]; static const void* g_camera[16];
extern "C" Byte __fastcall Row(const void* self, int, float* frame);
#pragma comment(linker, "/alternatename:@Row@12=?GetBestFrameInAimingAnim@CModeStrafe@NCreatureMode@@ABE_NAAM@Z")
static void Setup()
{
    int i; Tables(); for (i = 0; i < 160; ++i) g_physics[i] = NoSlot; for (i = 0; i < 16; ++i) g_camera[i] = NoSlot; g_physics[70] = PhysicsWay; g_aim[37] = AimPlace; g_camera[10] = Camera;
    W(At(0), 4) = (long)At(1); W(At(1), 0x64) = (long)At(2); W(At(1), 0x60) = (long)At(3); W(At(3), 0) = (long)g_physics; Crowd(At(1), 8, At(4)); W(At(4), 0) = (long)g_aim; if (Any(8)) B(At(5), 0x91) &= ~1; if (Any(4)) B(At(6), 0x21a) = 0;
    g_game[0] = At(7); W(At(7), 0x24) = (long)At(8); W(At(8), 0x34) = (long)At(10); W(At(10), 0) = (long)g_camera; for (i = 0; i < 3; ++i) F(At(9), 0x1c + 4 * i) = (Any(41) - 20) * 0.25f; W(At(0), 0x3c) = 1 + Any(40);
}
static long Own() { F(At(11), 0) = -7; return Row(At(0), 0, (float*)At(11)); }
static long Told()
{
    long s = (long)At(0), me = W(s, 4), aim, thing; float way[3], to[3], cosine, frames, part; double size; void* camera; bool valid = false; Str name; F(At(11), 0) = -7;
    StrMake(&name, 0, "WEAPON_FOCUS_01", -1); GetDummy((void*)W(me, 0x64), 0, &name, 0, 0, g_pos, g_right, 1); StrEnd(&name); Get((Byte*)me, 8, &aim); PhysicsWay((void*)W(me, 0x60), 0, way);
    thing = Targeted(aim); if (thing && !(B(thing, 0x91) & 1)) { thing = Targeted(aim); valid = (Byte)IsValid(me, thing, 45) != 0; }
    if (!(Byte)IsFirstPerson(GetPlayer(me)) && !B(GetPlayer(me), 0x21a)) { if ((Byte)AimPlace((void*)aim, 0, to, 1) && valid) { way[0] = to[0] - g_pos[0]; way[1] = to[1] - g_pos[1]; way[2] = to[2] - g_pos[2]; } }
    else { Camera((void*)W(W(g_game[0], 0x24), 0x34), 0, &camera); std::memcpy(way, (Byte*)camera + 0x1c, 12); }
    size = (double)way[1] * way[1] + (double)way[0] * way[0] + (double)way[2] * way[2]; if (!(size > (double)g_nothing_much * g_nothing_much)) return 0;
    cosine = (float)(1 / std::sqrt(size) * way[2]); if (cosine < -1) cosine = -1; else if (cosine > 1) cosine = 1; frames = (float)W(s, 0x3c);
    size = std::acos((double)cosine) * 0.15915494f; if (size < 0.011111111f) size = 0.011111111f; else if (size > 0.41944444f) size = 0.41944444f;
    size = (frames - 1.0) * (size - 0.011111111f) * 2.4489796f / frames; part = (float)(size < 0 ? 0 : size > 1 ? 1 : size); F(At(11), 0) = part; return 1;
}
enum { CASES = 300 }; static int g_seen = 0, g_least = 1 << 30;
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
    std::printf("008e9460_TEST PASS\n");
    return 0;
}
