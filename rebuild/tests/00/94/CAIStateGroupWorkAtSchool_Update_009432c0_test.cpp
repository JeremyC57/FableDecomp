// Links the row's object: CAIStateGroup_WorkAtSchool::Update(). The teacher stands at the blackboard or the desk of the school (+170), by the world's random number, and marks the village as being taught (+BC); within the school's times he looks at a pupil and
// teaches or talks, up to four times, and then goes to a pupil and talks to it crouching, and so on. Any part that fails, an empty school or a time outside ends the group.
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
struct V3 { float X, Y, Z; };
extern "C" long __fastcall GetVillage(long self) { Say("GetVillage %s\n", Val(self)); return (long)(self != (long)At(4) || B(At(14), 0) & 7 ? At(5) : 0); }
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@GetVillage@4")

extern "C" long __fastcall GetTimes(void* self, int, float* from, float* to) { Say("times of %s\n", Val((long)self)); *from = 100; *to = (float)Reply(24); return 1; }
#pragma comment(linker, "/alternatename:?GetSchoolTimes@CTCVillage@@QBE_NAAM0@Z=@GetTimes@16")
extern "C" long __fastcall GetWorld(long self) { Say("GetWorld %s\n", Val(self)); return (long)((F(At(7), 8) = (float)(Reply(3) ? 12 : Reply(24)), At(6))); }
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@GetWorld@4")
extern "C" long __fastcall GetDummyOf(void* thing, Str* name, long index, long flags, float* pos, float* right) { Say("deeper: "); return GetDummy(thing, 0, name, index, flags, pos, right, 1); }
#pragma comment(linker, "/alternatename:?GetDummyObjectRecursive@@YI_NPBVCThing@@ABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@@Z=@GetDummyOf@24")
extern "C" long __fastcall GetSeed(long self) { Say("GetSeed %s\n", Val(self)); return (long)(At(8)); }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@GetSeed@4")
extern "C" long __fastcall Turn(long a0) { Say("Turn %s\n", Val(a0)); return (long)((unsigned long)a0 >> 13 | (unsigned long)a0 << 19); }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
extern "C" long __fastcall MoveAndFace(void* self, int, V3 to, float near_, V3 look) { Say("move %s to %g %g %g, %g, facing %g %g %g\n", Val((long)self), to.X, to.Y, to.Z, near_, look.X, look.Y, look.Z); return Reply(8) ? 0x5A5A01 : 0x5A5A00; }
#pragma comment(linker, "/alternatename:?MoveAndFace@CAIStateGroup_WorkAtSchool@@IAE_NVC3DVector@@M0@Z=@MoveAndFace@36")
extern "C" long __fastcall GetPupil(long self, int, long a1) { Say("GetPupil %s %s\n", Val(self), Val(a1)); return (long)(Reply(6) ? At(9 + Reply(3)) : 0); }
#pragma comment(linker, "/alternatename:?GetRandomOccupiedSeatInBuilding@CAIStateGroup_WorkAtSchool@@IBEPAVCThingObject@@AAVCThingBuilding@@@Z=@GetPupil@12")
extern "C" long __fastcall DoNothing(long self) { Say("DoNothing %s\n", Val(self)); return (long)(Reply(5) ? 4 : Reply(5)); }
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@DoNothing@4")
extern "C" long __fastcall GetPos(long self) { Say("GetPos %s\n", Val(self)); return (long)(self + 0x100); }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
extern "C" long __fastcall LookAt(void* self, int, long repeat, V3 at, long frames, float angle) { Say("look %s %ld at %g %g %g, %ld %g\n", Val((long)self), repeat, at.X, at.Y, at.Z, frames, angle); return Reply(3) ? Reply(4) : 4; }
#pragma comment(linker, "/alternatename:?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z=@LookAt@32")
extern "C" long __fastcall Random(long a0, long a1) { Say("Random %s %s\n", Val(a0), Val(a1)); return (long)(Reply(4) ? Reply(4) : -3); }
#pragma comment(linker, "/alternatename:?GFRandom@@YIKKPAK@Z=@Random@8")
extern "C" long __fastcall Teach(long self, int, float a1) { Say("Teach %s %g\n", Val(self), a1); return ((Reply(12)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?StandAndTeach@CAIStateGroup_WorkAtSchool@@IAE_NM@Z=@Teach@12")
extern "C" long __fastcall Talk(long self, int, float a1) { Say("Talk %s %g\n", Val(self), a1); return ((Reply(12)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?StandAndTalk@CAIStateGroup_WorkAtSchool@@IAE_NM@Z=@Talk@12")
extern "C" long __fastcall Crouch(long self, int, float a1) { Say("Crouch %s %g\n", Val(self), a1); return ((Reply(6)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?CrouchAndTalk@CAIStateGroup_WorkAtSchool@@IAE_NM@Z=@Crouch@12")
extern "C" void __fastcall Terminate(long self) { Say("Terminate %s\n", Val(self)); }
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@Terminate@4")
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?Update@CAIStateGroup_WorkAtSchool@@MAEXXZ")
static void Setup() { int i, k; Brain(); Crowd(At(2), 0x23, Any(6) ? At(4) : 0); Crowd(At(3), 0x23, At(12)); W(At(2), 0x174) = Any(12) ? (long)At(3) : 0; W(At(3), 0x64) = (long)At(13); W(At(6), 0x1c) = (long)At(7); W(At(8), 0) = Any(30000) * 77777; for (i = 9; i < 12; ++i) for (k = 0; k < 3; ++k) F(At(i), 0x100 + 4 * k) = Any(99) * 0.5f; }
static long Own() { Row(At(0)); return 0; }
static bool Teaching(long s, Ptr* school)
{
    long member, i, side, *seed; float from, to, now, time; V3 board, desk, board_look, desk_look; Str name; Get((Byte*)PtrGet(school), 0x23, &member); GetTimes((void*)GetVillage(member), 0, &from, &to); now = F(W(GetWorld(s), 0x1c), 8);
    StrMake(&name, 0, "ACTION_POINT_BLACKBOARD", -1); GetDummy((void*)W(PtrGet(school), 0x64), 0, &name, 0, 0, &board.X, g_right, 1); StrEnd(&name); board_look.X = board.X + g_right[3]; board_look.Y = board.Y + g_right[4]; board_look.Z = board.Z + g_right[5];
    StrMake(&name, 0, "ACTION_POINT_DESK", -1); GetDummyOf(PtrGet(school), &name, 0, 0, &desk.X, g_right); StrEnd(&name); desk_look.X = desk.X + g_right[3]; desk_look.Y = desk.Y + g_right[4]; desk_look.Z = desk.Z + g_right[5];
    for (;;) {
        seed = (long*)GetSeed(s); *seed = *seed * 0x24a1 + 0x24df; *seed = Turn(*seed); side = *seed & 1; if (!(Byte)(side ? MoveAndFace((void*)s, 0, board, 0, board_look) : MoveAndFace((void*)s, 0, desk, 0, desk_look))) return false;
        if (Get(Me(), 0x23, &member) && GetVillage(member)) B(GetVillage(member), 0xbc) = 1;
        while (!GetPupil(s, 0, (long)PtrGet(school))) if (DoNothing(s) != 4) return false;
        time = F(W(GetWorld(s), 0x1c), 8); if (!PtrGet(school)) return false; if (to > now ? time > to || time < now : time > to && time < now) return false;
        for (i = 0; i < 4; ++i) {
            long pupil = GetPupil(s, 0, (long)PtrGet(school)), n; if (!pupil) break; do n = GetPos(pupil); while (LookAt((void*)s, 0, 2, *(V3*)n, 0x11, 0.0027777f) == 4);
            n = Random(4, GetSeed(s)); float seconds = (float)((double)(unsigned long)n + 3); if (!(Byte)(side ? Teach(s, 0, seconds) : Talk(s, 0, seconds))) return false;
        }
        long pupil = GetPupil(s, 0, (long)PtrGet(school)); if (!pupil) continue; { V3 look = *(V3*)GetPos(pupil), to_ = *(V3*)GetPos(pupil); if (!(Byte)MoveAndFace((void*)s, 0, to_, 1, look)) return false; }
        seed = (long*)GetSeed(s); *seed = *seed * 0x24a1 + 0x24df; *seed = Turn(*seed); if (!(Byte)Crouch(s, 0, (float)((unsigned long)*seed % 3 + 2))) return false;
    }
}
static long Told() { long s = (long)At(0); Ptr school; void* building = PtrGet((Ptr*)(Me() + 0x170)); PtrMake(&school); PtrSet(&school, 0, building); if (PtrGet(&school)) Teaching(s, &school); Terminate(s); PtrEnd(&school); return 0; }
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingBuilding@@@@UAEPAXI@Z=_Never")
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
    std::printf("009432c0_TEST PASS\n");
    return 0;
}
