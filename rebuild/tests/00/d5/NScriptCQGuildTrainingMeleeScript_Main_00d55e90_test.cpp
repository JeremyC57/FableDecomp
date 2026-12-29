// Behaviour test of 0x00D55E90, run on the object of the row: three bindings, the guildmaster and Whisper are put in place, the intro is played, then the tutorial
// Every call that leaves the function goes to a stand-in, which writes its name and arguments into a log; what is made has to be ended once. Each case runs to its end
// and then once more for every question whether the thread ends, with "yes" as the answer: the log has to stop there, apart from the text given behind the number of the question.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long D;
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)

// The log: one word per call that leaves the function, with its arguments; a watched field that changed is noted before the next call.
static char g_log[24000]; static int g_len;
static void Put(const char* text) { int n = (int)strlen(text); if (g_len + n < (int)sizeof g_log) { memcpy(g_log + g_len, text, n + 1); g_len += n; } }
struct Watch { const char* name; unsigned char* at; int size; long old; };
static Watch g_watch[16]; static int g_watches;
static void Look() { for (int i = 0; i < g_watches; ++i) { Watch& w = g_watch[i]; long now = 0; memcpy(&now, w.at, w.size); if (now != w.old) { char b[80]; sprintf(b, "{%s=%ld} ", w.name, now); Put(b); w.old = now; } } }

// Everything that is made has to be ended once: strings, scripted objects, maps, vectors, reference blocks, memory.
static const void* g_live[400]; static char g_kind[400]; static int g_lives;
static int Find(const void* p, char kind) { for (int i = 0; i < g_lives; ++i) if (g_live[i] == p && g_kind[i] == kind) return i; return -1; }
static void Born(const void* p, char kind) { CHECK(Find(p, kind) < 0); g_live[g_lives] = p; g_kind[g_lives++] = kind; }
static void Dead(const void* p, char kind) { int i = Find(p, kind); if (i < 0) { ++g_fails; printf("ends something that is not there: %c after %s\n", kind, g_log); return; } --g_lives; g_live[i] = g_live[g_lives]; g_kind[i] = g_kind[g_lives]; }
static void Alive(const void* p, char kind) { if (Find(p, kind) < 0) { ++g_fails; printf("uses something that is not there: %c after %s\n", kind, g_log); } }

static char g_heap[600000]; static unsigned g_top;                       // memory is never given out twice, so nothing freed is read
static void* Take(unsigned size, char kind) { void* p = g_heap + g_top; g_top += (size + 15) & ~15u; CHECK(g_top < sizeof g_heap); memset(p, 0x5a, size); Born(p, kind); return p; }
static D g_this[0x100], g_parent[0x100], g_master[0x100];
static D* g_head;                                                        // the head node of a map that the function has inline
static bool g_inside;                                                    // while the function runs; the C library asks for memory too
extern "C" void* __cdecl malloc(unsigned size) { static char own[100000]; static unsigned at; if (g_inside) { D* h = (D*)Take(size, 'm'); if (size == 0x24) g_head = h; return h; } void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void* p) { if (p && g_inside) { Dead(p, 'm'); if (p == g_head) { CHECK(!(char)g_head[0] && !g_head[1] && g_head[2] == (D)p && g_head[3] == (D)p); g_head = 0; } } }
static unsigned g_size;                                                  // of the last request
void* __cdecl operator new(unsigned size) { g_size = size; return Take(size, 'n'); }
void __cdecl operator delete(void* p) { if (p) Dead(p, 'n'); }

struct Block { long count; void (__fastcall* end)(void*); void* data; };  // the counted reference: block and object end together
struct Impl { void** table; const char* name; D pad[2]; };                // the object behind a script thing
struct Thing { void** table; Impl* impl; Block* block; };                 // CScriptThing, 12 bytes
struct Object { void** table; D link; Impl* impl; Block* block; };        // the scripted-thing and movie objects, 16 bytes
struct Vec { Thing* first; Thing* last; Thing* limit; };
struct Map { D* head; D count; D compare; };
static void* g_things[79]; static void* g_objects[30];
static Impl* New(const char* name) { Impl* p = (Impl*)Take(sizeof(Impl), 'i'); p->table = g_things; p->name = name; return p; }
static void __fastcall EndImpl(void* p) { Dead(p, 'i'); }
static Block* NewBlock(void* data) { Block* b = (Block*)operator new(sizeof(Block)); b->count = 1; b->end = EndImpl; b->data = data; return b; }
static void Drop(Impl*& impl, Block*& block) { if (block && --block->count == 0) { block->end(block->data); operator delete(block); } impl = 0; block = 0; }
static void Make(Thing* t, const char* name) { t->table = g_things; t->impl = New(name); t->block = NewBlock(t->impl); }
static const char* Name(const Thing* t) { const Impl* p = t->table == g_things && (const void*)t != 0 && Find(t, 'i') >= 0 ? (const Impl*)t : t->impl; return p ? p->name : "nobody"; }
static const char* Name(const Object* o) { return o->impl ? o->impl->name : "empty"; }
static const char* Keep(const char* a, const char* b = "", const char* c = "") { static char pool[60000]; static int at; char* p = pool + at; sprintf(p, "%s%s%s", a, b, c); at += (int)strlen(p) + 1; CHECK(at < (int)sizeof pool); return p; }
static const char* Text(D string) { Alive((void*)string, 's'); return *(const char**)string; }
static void NewText(D string, const char* text) { *(const char**)string = text; Born((void*)string, 's'); }

struct Cast { const Map* map; const char* key; Object object; }; static Cast g_cast[24]; static int g_casts;
static void EndCast(const Map* m) { for (int i = 0; i < g_casts; ++i) if (m ? g_cast[i].map == m : g_cast[i].map != 0) { Drop(g_cast[i].object.impl, g_cast[i].object.block); Dead(&g_cast[i].object, 'o'); g_cast[i].map = 0; } }
static float g_place[24][3]; static int g_places;

// What the outside answers: "Name=1,0,2" gives the answers in turn, the last one stays.
static const char* g_answers; static int g_asked[40]; static long g_stop, g_queries; static int g_mark[200];
static double Answer(const char* name, double usual)
{
    const char* p = g_answers; int n = (int)strlen(name), k = 0;
    for (; p && *p; ++k) {
        const char* e = strchr(p, ';');
        if (!strncmp(p, name, n) && p[n] == '=') { p += n; for (int i = g_asked[k]++; ; --i) { ++p; const char* c = strpbrk(p, ",;"); if (i <= 0 || !c || *c == ';') return atof(p); p = c; } }
        p = e ? e + 1 : 0;
    }
    return usual;
}
static unsigned char* g_flip; static int g_frames;                         // the flag that another thread sets at frame "flip"
struct Sig { const char* name; char kind; const char* args; char back; };   // kind: g game, t thing, o scripted object, m member, f free __fastcall
static float g_float; static const void* g_object;                       // the script interface
static D Do(const Sig& s, D self, D second, D* stack)
{
    char b[400]; D regs[2]; int used = 0; long made = 0; D hidden = 0, a[8]; regs[0] = self; regs[1] = second; Look(); if (s.kind == 'g') CHECK((const void*)self == g_object);
    if (s.kind == 'f') { if (s.back == 'S' || s.back == 'T') { hidden = regs[used++]; } } else if (s.back == 'S' || s.back == 'T') hidden = *stack++;
    if (!strcmp(s.name, "Terminating")) { CHECK(self == (D)g_this); g_mark[g_queries++] = g_len; Put("? "); return g_queries >= g_stop; }
    if (s.kind == 'm' && self != (D)g_this) Put(self == (D)g_parent ? "parent." : "other."); Put(s.name); if (s.kind == 't') { sprintf(b, "[%s]", Name((Thing*)self)); Put(b); } if (s.kind == 'o') { sprintf(b, "[%s]", Name((Object*)self)); Put(b); Alive((void*)self, 'o'); } Put("(");
    for (int i = 0; s.args[i]; ++i) {
        char c = s.args[i]; if (i) Put(",");
        if (s.kind == 'f' && used < 2 && !strchr("fXVC", c)) a[i] = regs[used++]; else { a[i] = c == 'X' || c == 'V' ? (D)stack : *stack; stack += c == 'X' ? 3 : 1; }
        switch (c) {
        case 'S': Put(Text(a[i])); break;
        case 'V': Put(Text(a[i])); Dead((void*)a[i], 's'); break;
        case 'z': Put((const char*)a[i]); break;
        case 'T': Put(Name((Thing*)a[i])); break;
        case 'X': { Thing* t = (Thing*)a[i]; Put(Name(t)); CHECK(t->block && t->block->count > 1); Drop(t->impl, t->block); break; }
        case 'Q': Put(Name((Thing*)(a[i] + 4))); break;
        case 'H': case 'K': Alive((void*)a[i], 'o'); Put(Name((Object*)a[i])); break;
        case 'M': { const Map* m = (Map*)a[i]; Put("{"); for (int k = 0; k < g_casts; ++k) if (g_cast[k].map == m) { sprintf(b, "%s:%s ", g_cast[k].key, Name(&g_cast[k].object)); Put(b); } Put("}"); break; }
        case 'f': sprintf(b, "%g", *(float*)&a[i]); Put(b); break;
        case 'P': { float* v = (float*)a[i]; sprintf(b, "%g %g %g", v[0], v[1], v[2]); Put(b); break; }
        case 'b': sprintf(b, "%d", (int)(a[i] & 0xff)); Put(b); break;
        case 'C': sprintf(b, "#%08lx", a[i]); Put(b); break;
        case 'p': Put(a[i] ? "there" : "0"); break;
        case 'W': case 'U': Put("list"); break;
        default: sprintf(b, "%ld", (long)a[i]); Put(b);
        }
    }
    Put(") ");
    const char* n = s.name;
#define IS(x) (!strcmp(n, x))
    if (IS("StartScriptingEntity")) { made = (long)Answer(n, 1); if (made) { Object* o = (Object*)a[1]; Drop(o->impl, o->block); o->impl = New(Name((Thing*)a[0])); o->block = NewBlock(o->impl); } return made; }
    if (IS("StartMovieSequence")) { Object* o = (Object*)a[1]; CHECK(!o->impl && !o->block); o->impl = New("movie"); o->block = NewBlock(o->impl); return 0; }
    if (IS("NewScriptFrame")) { if (g_flip && ++g_frames == (int)Answer("flip", 0)) { *g_flip = 1; Look(); } return 0; }
    if (IS("IsValid")) return ((Object*)self)->impl != 0;
    if (IS("Release")) { Drop(((Object*)self)->impl, ((Object*)self)->block); return 0; }
    if (IS("assign")) { Object* o = (Object*)self; Object* f = (Object*)a[0]; if (f->block) ++f->block->count; Drop(o->impl, o->block); o->impl = f->impl; o->block = f->block; return self; }
    if (IS("GetPos")) { float* v = g_place[g_places++]; v[0] = (float)strlen(Name((Thing*)self)); v[1] = 2; v[2] = 3; return (D)v; }
    if (IS("AreAllThingsInVectorDead")) return (D)(long)Answer(n, 0);
    for (int i = 0; s.args[i]; ++i) {
        if (s.args[i] == 'W') { Vec* v = (Vec*)a[i]; int k = (int)Answer(n, 2); for (Thing* t = v->first; t != v->last; ++t) Drop(t->impl, t->block); if (v->first) free(v->first); v->first = v->last = v->limit = 0; if (k) { v->first = (Thing*)Take(k * sizeof(Thing), 'm'); v->last = v->limit = v->first + k; } for (int j = 0; j < k; ++j) { sprintf(b, "%d", j); Make(v->first + j, Keep(n[3] == 'A' && i && s.args[0] == 'S' ? Text(a[0]) : "follower", "#", b)); } return k; }
        if (s.args[i] == 'U') { D** v = (D**)a[i]; int k = (int)Answer(n, 0); if (k) { if (v[0]) free(v[0]); v[0] = (D*)Take(k * 4, 'm'); v[1] = v[2] = v[0] + k; } return k != 0; }
    }
    if (s.back == 'T') { Make((Thing*)hidden, IS("GetScriptThing") ? Keep(Name((Object*)self)) : s.args[0] == 'S' ? Keep(Text(a[0]), IS("GetThingWithScriptName") ? "" : "!") : "thing"); return hidden; }
    if (s.back == 'S') { const char* t = IS("GetDataString") ? Keep("3") : IS("GetActiveQuestName") ? "Q_Active" : IS("GFIntToCharString") ? (sprintf(b, "%ld", (long)a[0]), Keep(b)) : IS("join") ? Keep(s.args[0] == 'z' ? (const char*)a[0] : Text(a[0]), s.args[1] == 'z' ? (const char*)a[1] : Text(a[1])) : "text"; NewText(hidden, t); return hidden; }
    if (s.back == 'R') { static Thing hero; if (!hero.impl || Find(hero.impl, 'i') < 0) { hero.table = g_things; static Impl h; h.table = g_things; h.name = "hero"; hero.impl = &h; hero.block = 0; } return (D)&hero; }
    if (IS("GFCharStringToInt")) return atoi(Text(a[0]));
    if (s.back == 'f') { g_float = (float)Answer(n, IS("GetHealth") ? 1 : 0); return 0; }
    return (D)(long)Answer(n, 0);
}
struct A1 { D v[1]; }; struct A2 { D v[2]; }; struct A3 { D v[3]; }; struct A4 { D v[4]; }; struct A5 { D v[5]; };
#define CALL0(id, sig) extern "C" D __fastcall id(D c, D d) { static const Sig s = sig; return Do(s, c, d, 0); }
#define CALL(n, id, sig) extern "C" D __fastcall id(D c, D d, A##n a) { static const Sig s = sig; return Do(s, c, d, a.v); }
#define FCALL0(id, sig) extern "C" float __fastcall id(D c, D d) { static const Sig s = sig; Do(s, c, d, 0); return g_float; }
#define FCALL(n, id, sig) extern "C" float __fastcall id(D c, D d, A##n a) { static const Sig s = sig; Do(s, c, d, a.v); return g_float; }
#define SIG(name, kind, args, back) { name, kind, args, back }
static void Nothing() { printf("a slot that the function has no business with, after %s\n", g_log); exit(1); }
extern "C" void __cdecl Unused() { printf("unexpected call after %s\n", g_log); exit(1); }                 // what only other functions of the object use
extern "C" D __fastcall EndThing(D self, D, A1 a) { CHECK(a.v[0] == 0); Thing* t = (Thing*)self; Drop(t->impl, t->block); return self; }      // slot 0 of a thing
extern "C" void __fastcall Alloc_CMeleeThunder(D, D, A1) { }
extern "C" void __fastcall Alloc_CMeleeOpponent(D, D, A1) { }
extern "C" void __fastcall Alloc_CTheRealGuildmaster(D, D, A1) { }
// CEntityScriptBinding: name +4, script +8, factory +0x10, valid +0x14, flags +0x18.
extern "C" void __fastcall AddBinding(D self, D, A1 a)
{
    D* p = (D*)a.v[0]; char b[80]; Look(); CHECK(g_size == 0x1c); CHECK(p[2] == self && *(unsigned char*)(p + 5) == 1); sprintf(b, ",%ld) ", (long)p[6]); Put("AddEntityScriptBinding("); Put(Text((D)(p + 1))); Put(",");
    if (p[4] == (D)Alloc_CMeleeThunder) Put("CMeleeThunder::Alloc");
    if (p[4] == (D)Alloc_CMeleeOpponent) Put("CMeleeOpponent::Alloc");
    if (p[4] == (D)Alloc_CTheRealGuildmaster) Put("CTheRealGuildmaster::Alloc");
    Put(b); Dead(p + 1, 's'); operator delete(p);
}
extern "C" void __fastcall EndObject(D self, D) { Object* o = (Object*)self; CHECK(!o->impl && !o->block); Dead(o, 'o'); }
extern "C" void __fastcall EndMoviePointer(D self, D) { Drop(*(Impl**)self, *(Block**)(self + 4)); }
extern "C" D __fastcall MakeObject(D self, D) { Born((void*)self, 'o'); ((Object*)self)->link = 0; return self; }
extern "C" void __fastcall EndBase(D, D) { }
extern "C" D __fastcall CopyText(D self, D, A1 a) { NewText(self, Text(a.v[0])); return self; }
CALL0(AddLogbookStoryEntry, SIG("AddLogbookStoryEntry", 'f', "i", 'v'))
extern "C" void __fastcall EndMap(D self, D) { Map* m = (Map*)self; if (Find(m, 'p') >= 0) Dead(m, 'p'); EndCast(m); if (m->head) { g_head = 0; free(m->head); } }
CALL(4, RunCutsceneMacro, SIG("RunCutsceneMacro", 'f', "SMppbb", 'v'))
CALL(1, AssignScripted, SIG("assign", 'o', "H", 'i'))
// The place of a key in the cast: the test holds it, and gives an inline map a root so that its end has something to erase.
extern "C" D __fastcall CastSlot(D self, D, A1 a)
{
    Map* m = (Map*)self; const char* key = Text(a.v[0]); if (Find(m, 'p') < 0) { Born(m, 'p'); if (m->head) CHECK(m->head == g_head && !m->count && !(char)g_head[0] && !g_head[1] && g_head[2] == (D)g_head && g_head[3] == (D)g_head); } if (m->head) { m->count = 1; m->head[1] = 0x1234; }
    for (int i = 0; i < g_casts; ++i) if (g_cast[i].map == m && !strcmp(g_cast[i].key, key)) return (D)&g_cast[i].object;
    Cast& c = g_cast[g_casts++]; c.map = m; c.key = key; memset(&c.object, 0, sizeof c.object); c.object.table = g_objects; Born(&c.object, 'o');
    if (Answer("full", 0)) { c.object.impl = New("old"); c.object.block = NewBlock(c.object.impl); }                      // a place that holds something already: it has to be let go
    return (D)&c.object;
}
CALL0(Terminating, SIG("Terminating", 'm', "", 'b'))
CALL0(Release, SIG("Release", 'o', "", 'v'))
CALL0(IsValid, SIG("IsValid", 'o', "", 'b'))
CALL0(PostAddScriptedEntities, SIG("PostAddScriptedEntities", 'm', "", 'v'))
extern "C" void __fastcall EndText(D self, D) { Dead((void*)self, 's'); }
extern "C" D __fastcall MakeText(D self, D, A2 a) { CHECK((long)a.v[1] == -1); NewText(self, (const char*)a.v[0]); return self; }
CALL0(t_GetPos, SIG("GetPos", 't', "", 'P'))
CALL0(g_NewScriptFrame, SIG("NewScriptFrame", 'g', "", 'v'))
CALL(3, g_StartScriptingEntity, SIG("StartScriptingEntity", 'g', "THi", 'b'))
CALL0(g_MsgIsTutorialClickedPast, SIG("MsgIsTutorialClickedPast", 'g', "", 'b'))
CALL0(g_PostAddScriptedEntities, SIG("PostAddScriptedEntities", 'g', "", 'v'))
CALL(1, t_SetFriendsWithEverythingFlag, SIG("SetFriendsWithEverythingFlag", 't', "b", 'v'))
CALL0(g_GetHero, SIG("GetHero", 'g', "", 'R'))
CALL(2, g_GetThingWithScriptName, SIG("GetThingWithScriptName", 'g', "S", 'T'))
CALL(5, g_CreateCreature, SIG("CreateCreature", 'g', "SPSb", 'T'))
CALL(1, g_DisplayTutorial, SIG("DisplayTutorial", 'g', "i", 'b'))
CALL(4, g_SetQuestCardObjective, SIG("SetQuestCardObjective", 'g', "SSSS", 'v'))
CALL(2, g_StartMovieSequence, SIG("StartMovieSequence", 'g', "SK", 'v'))
CALL(1, g_FixMovieSequenceCamera, SIG("FixMovieSequenceCamera", 'g', "b", 'v'))
CALL(1, g_PauseAllNonScriptedEntities, SIG("PauseAllNonScriptedEntities", 'g', "b", 'v'))
CALL(3, g_EntityTeleportToThing, SIG("EntityTeleportToThing", 'g', "TTb", 'v'))
CALL(2, g_EntitySetAllowBossPhaseChanges, SIG("EntitySetAllowBossPhaseChanges", 'g', "Tb", 'v'))
CALL(2, g_EntitySetInFaction, SIG("EntitySetInFaction", 'g', "TS", 'v'))
static void* g_game[918];
extern "C" void __fastcall Subject(void* self);
#pragma comment(linker, "/alternatename:@Subject@4=?Main@CQ_GuildTrainingMeleeScript@NScript@@UAEXXZ")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@EndObject@8")
#pragma comment(linker, "/alternatename:??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ=@EndMoviePointer@8")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@MakeObject@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:?AddLogbookStoryEntry@@YIXJ@Z=@AddLogbookStoryEntry@8")
#pragma comment(linker, "/alternatename:??1?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE@XZ=@EndMap@8")
#pragma comment(linker, "/alternatename:?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z=@RunCutsceneMacro@24")
#pragma comment(linker, "/alternatename:??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z=@AssignScripted@12")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z=@CastSlot@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@Release@8")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@IsValid@8")
#pragma comment(linker, "/alternatename:?PostAddScriptedEntities@CScriptBase@@QAEXXZ=@PostAddScriptedEntities@8")
#pragma comment(linker, "/alternatename:?Alloc@CMeleeThunder@CQ_GuildTrainingMeleeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@Alloc_CMeleeThunder@12")
#pragma comment(linker, "/alternatename:?Alloc@CMeleeOpponent@CQ_GuildTrainingMeleeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@Alloc_CMeleeOpponent@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndText@8")
#pragma comment(linker, "/alternatename:?AddEntityScriptBinding@CScriptBase@@QAEXPAVCEntityScriptBindingBase@@@Z=@AddBinding@12")
#pragma comment(linker, "/alternatename:?Alloc@CTheRealGuildmaster@CQ_GuildTrainingMeleeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z=@Alloc_CTheRealGuildmaster@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_GuildTrainingMeleeScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z=_Unused")
struct Tail { int at; const char* text; };
struct Case { const char* answers; int set; long stop; const char* log; Tail tails[1]; };
static Thing* g_me;
static const Case g_cases[] = {
    { "StartScriptingEntity=0,1,0,1;DisplayTutorial=1;MsgIsTutorialClickedPast=0,1", 0, 1 << 30, "AddEntityScriptBinding(TheRealGuildmaster,CTheRealGuildmaster::Alloc,1) AddEntityScriptBinding(MeleeOpponent,CMeleeOpponent::Alloc,1) "
     "AddEntityScriptBinding(MeleeThunder,CMeleeThunder::Alloc,1) PostAddScriptedEntities() PostAddScriptedEntities() GetThingWithScriptName(M_MeleeTeacherStand) "
     "GetThingWithScriptName(TheRealGuildmaster) EntityTeleportToThing(TheRealGuildmaster,M_MeleeTeacherStand,0) GetThingWithScriptName(MK_GTWU_WHISPER) "
     "GetPos[MK_GTWU_WHISPER]() CreateCreature(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE,15 2 3,MeleeOpponent,0) "
     "EntitySetInFaction(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!,FACTION_HERO) SetFriendsWithEverythingFlag[CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!](1) "
     "IsValid[empty]() StartScriptingEntity(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!,empty,4) NewScriptFrame() ? "
     "StartScriptingEntity(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!,empty,4) ? EntitySetAllowBossPhaseChanges(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!,0) "
     "IsValid[empty]() GetHero() StartScriptingEntity(hero,empty,4) NewScriptFrame() ? GetHero() StartScriptingEntity(hero,empty,4) ? assign[empty](hero) "
     "assign[empty](CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!) StartMovieSequence(,empty) PauseAllNonScriptedEntities(1) FixMovieSequenceCamera(1) "
     "RunCutsceneMacro(CS_GUILD_MELEE_INTRO,{HERO:hero WHISPER:CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE! },0,0,0,1) FixMovieSequenceCamera(0) {TalkedToWhisper=1} "
     "PauseAllNonScriptedEntities(0) SetQuestCardObjective(Q_GuildTraining,TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_03,,) AddLogbookStoryEntry(40) DisplayTutorial(26) ? "
     "MsgIsTutorialClickedPast() NewScriptFrame() ? MsgIsTutorialClickedPast() ? ", { { 0, 0 } } },
    { "DisplayTutorial=0", 0, 1 << 30, "AddEntityScriptBinding(TheRealGuildmaster,CTheRealGuildmaster::Alloc,1) AddEntityScriptBinding(MeleeOpponent,CMeleeOpponent::Alloc,1) "
     "AddEntityScriptBinding(MeleeThunder,CMeleeThunder::Alloc,1) PostAddScriptedEntities() PostAddScriptedEntities() GetThingWithScriptName(M_MeleeTeacherStand) "
     "GetThingWithScriptName(TheRealGuildmaster) EntityTeleportToThing(TheRealGuildmaster,M_MeleeTeacherStand,0) GetThingWithScriptName(MK_GTWU_WHISPER) "
     "GetPos[MK_GTWU_WHISPER]() CreateCreature(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE,15 2 3,MeleeOpponent,0) "
     "EntitySetInFaction(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!,FACTION_HERO) SetFriendsWithEverythingFlag[CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!](1) "
     "IsValid[empty]() StartScriptingEntity(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!,empty,4) ? "
     "EntitySetAllowBossPhaseChanges(CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!,0) IsValid[empty]() GetHero() StartScriptingEntity(hero,empty,4) ? assign[empty](hero) "
     "assign[empty](CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE!) StartMovieSequence(,empty) PauseAllNonScriptedEntities(1) FixMovieSequenceCamera(1) "
     "RunCutsceneMacro(CS_GUILD_MELEE_INTRO,{HERO:hero WHISPER:CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE! },0,0,0,1) FixMovieSequenceCamera(0) {TalkedToWhisper=1} "
     "PauseAllNonScriptedEntities(0) SetQuestCardObjective(Q_GuildTraining,TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_03,,) AddLogbookStoryEntry(40) DisplayTutorial(26) ", { { 0, 0 } } },
};
#define FIELD(base, offset, type) (*(type*)((char*)base + offset))
static void WatchField(const char* name, void* at, int size) { Watch& w = g_watch[g_watches++]; w.name = name; w.at = (unsigned char*)at; w.size = size; w.old = 0; memcpy(&w.old, at, size); }
static void Run(const Case& c, long stop)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_top = 0; g_casts = 0; g_places = 0; g_watches = 0; g_flip = 0; g_frames = 0; g_queries = 0; g_stop = stop; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked);
    memset(g_this, 0, sizeof g_this); memset(g_parent, 0, sizeof g_parent); memset(g_master, 0, sizeof g_master); static void** game = g_game; g_object = &game; int set = c.set; (void)set; g_me = 0;
    FIELD(g_this, 0x40, void*) = &game;
    WatchField("TalkedToWhisper", (char*)g_this + 0x50, 1);
    int before = g_lives; g_inside = true; Subject(g_this); Look();
    EndCast(0);
    g_inside = false; if (g_me) { CHECK(g_me->block && g_me->block->count == 1); }
    if (g_lives != before) { ++g_fails; printf("left over: %d, first %c, after %s\n", g_lives - before, g_kind[before], g_log); }
}
int main()
{
    int i, k; for (i = 0; i < 918; ++i) g_game[i] = (void*)Nothing; for (i = 0; i < 79; ++i) g_things[i] = (void*)Nothing; for (i = 0; i < 30; ++i) g_objects[i] = (void*)Nothing; g_things[0] = (void*)EndThing;
    g_things[6] = (void*)t_GetPos;
    g_game[7] = (void*)g_NewScriptFrame;
    g_game[8] = (void*)g_StartScriptingEntity;
    g_game[41] = (void*)g_MsgIsTutorialClickedPast;
    g_game[64] = (void*)g_PostAddScriptedEntities;
    g_things[67] = (void*)t_SetFriendsWithEverythingFlag;
    g_game[70] = (void*)g_GetHero;
    g_game[72] = (void*)g_GetThingWithScriptName;
    g_game[91] = (void*)g_CreateCreature;
    g_game[118] = (void*)g_DisplayTutorial;
    g_game[296] = (void*)g_SetQuestCardObjective;
    g_game[370] = (void*)g_StartMovieSequence;
    g_game[371] = (void*)g_FixMovieSequenceCamera;
    g_game[379] = (void*)g_PauseAllNonScriptedEntities;
    g_game[472] = (void*)g_EntityTeleportToThing;
    g_game[521] = (void*)g_EntitySetAllowBossPhaseChanges;
    g_game[601] = (void*)g_EntitySetInFaction;
    for (i = 0; i < (int)(sizeof g_cases / sizeof *g_cases); ++i) {
        const Case& c = g_cases[i]; static char full[sizeof g_log]; static int mark[200]; Run(c, c.stop); long n = g_queries; memcpy(full, g_log, sizeof full); memcpy(mark, g_mark, sizeof mark);
        if (strcmp(full, c.log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, full, c.log); }
        for (k = 1; k <= n && k < 200; ++k) {
            Run(c, k); int at = mark[k - 1] + 2; const char* tail = ""; for (int t = 0; t < (int)(sizeof c.tails / sizeof *c.tails); ++t) if (c.tails[t].at == k) tail = c.tails[t].text;
            if (g_queries != k || strncmp(g_log, full, at) || strcmp(g_log + at, tail)) { ++g_fails; printf("case %d stopped at question %d ran\n%s\n", i, k, g_log); }
        }
    }
    if (g_fails) { printf("00d55e90_TEST FAIL\n"); return 1; }
    printf("00d55e90_TEST PASS\n");
    return 0;
}
