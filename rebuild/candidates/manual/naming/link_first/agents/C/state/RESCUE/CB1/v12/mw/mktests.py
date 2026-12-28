"""mktests.py: tests of 00d22880 and 00e96660; common stand-ins, the trace of a run as text, every early end of the thread worked out from that text"""
import os,subprocess
L=os.environ['L']; N=L+'/v12/mw/test/'; os.makedirs(N,exist_ok=True)
src=open(L+'/v12/mv/mktests.py').read(); exec(src[src.index("HANDLE="):src.index('ALT=[')])
CUT='?RunCutsceneMacro@@YIXABVCCharString@@AAV'+MAP+'PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z'
SAME={'??0CCharString@@QAE@PBDJ@Z':'@MakeString@16','??1CCharString@@QAE@XZ':'@EndString@4','?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ':'@Terminating@4',
'?IsValid@%s@@QBE_NXZ'%HANDLE:'@HandleValid@4','?Release@%s@@QAEXXZ'%HANDLE:'@ReleaseHandle@4','??A%sQAEAAV%s@@ABVCCharString@@@Z'%(MAP,HANDLE):'@FindCast@12','??1%sQAE@XZ'%MAP:'@EndCast@4',
'??0CBaseObject@@IAE@XZ':'@MakeBase@4','??1CBaseObject@@MAE@XZ':'@EndBase@4',CUT:'@Cutscene@24','?NullCoord@CScriptThing@@1VC3DVector@@A':'_NullPosition'}
OWN={'00d22880':{'??4CBaseObject@@IAEAAV0@ABV0@@Z':'@AssignBase@12','??4?$CCountedPointer@V%s@@@@QAEAAV0@ABV0@@Z'%HANDLE:'@AssignPointer@12','?IsDistanceBetweenThingsOver@@YI_NABVCScriptThing@@0M@Z':'@Distance@12',
 '??1CScriptThing@@UAE@XZ':'@EndThing@4','??0CScriptThing@@QAE@ABV0@@Z':'@CopyThing@12','?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z':'@SetPredicate@12',
 '?IsPerformingScriptTask@':'@Performing@4','?MoveToPosition@':'@MoveTo@28','?ClearCommands@':'@ClearCommands@4'},
'00e96660':{'??4%s@@QAEAAV0@ABV0@@Z'%HANDLE:'@AssignHandle@12','?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z':'@Distance@12','??1CBaseClass@@UAE@XZ':'@EndClass@4',
 '?SendBodyguardsToTheRightPlace@CV_HauntedHouseScript@NScript@@QAEXVCCharString@@0@Z':'@Bodyguards@16'}}
COMMON=r'''#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SString { const char* text; };                                                      // CCharString
struct SInfo { unsigned long count; void (__fastcall* drop)(void*); void* data; };         // CCPPointerInfo
struct SVector { float x, y, z; };                                                         // C3DVector
struct SImp { void** table; const char* name; SVector position; };                         // what a CScriptThing points at
struct SThing { const void* table; SImp* data; SInfo* info; };                             // CScriptThing, 0xc bytes
struct SHandle { const void* table; void* pointer; void* data; SInfo* info; };             // the scripted handle and the movie, 0x10 bytes
struct SGame { void** table; };
struct SScript { void* table; SGame* game; SThing me; unsigned char* parent; unsigned char* master; };   // the entity script: Game +4, Me +8, ParentClass +0x14, PMasterData +0x18

static char g_trace[16384]; static int g_length, g_faults, g_checks, g_stop, g_distance, g_grants, g_frames;
static int g_near, g_start, g_open, g_end; static bool g_valid, g_nowhere; static unsigned long g_count;   // what the case asks for
static const SString* g_strings[16]; static int g_live;
static void* g_slots[700]; static void* g_thingSlots[79]; static void* g_impSlots[79]; static SGame g_game = { g_slots };
static SImp g_imps[12]; static SImp g_meImp = { g_impSlots, "me" }; static SImp g_heroImp = { g_impSlots, "hero" }; static SThing g_hero = { g_thingSlots, &g_heroImp, 0 };
static struct { const void* at; char name[48]; } g_made[12]; static int g_objects;          // what is made and not ended yet
static SInfo g_infos[16]; static int g_infoState[16], g_infoCount;                          // 1 in use, 2 dropped, 3 freed
static SHandle g_entry; static void** g_cast;
static unsigned char g_parent[0x5c], g_master[0x64]; static SScript g_script;
extern "C" SVector NullPosition; SVector NullPosition;
extern "C" const int BaseTable; extern "C" const int MovieTable; extern "C" const int HandleTable;   // the class tables that the row's object writes
#pragma comment(linker, "/alternatename:_BaseTable=??_7CScriptGameResourceObjectBase@@6B@")
#pragma comment(linker, "/alternatename:_MovieTable=??_7CScriptGameResourceObjectMovieBase@@6B@")
#pragma comment(linker, "/alternatename:_HandleTable=??_7CScriptGameResourceObjectScriptedThingBase@@6B@")

static void Say(const char* what)
{
    int n = strlen(what); if (g_length + n + 2 > (int)sizeof g_trace) { ++g_faults; return; }
    memcpy(g_trace + g_length, what, n); g_trace[g_length + n] = '\n'; g_trace[g_length += n + 1] = 0;
}
static void Say(const char* what, const char* a, const char* b = 0, const char* c = 0, const char* d = 0)
{
    char line[400]; sprintf(line, "%s %s%s%s%s%s%s%s", what, a, b ? " " : "", b ? b : "", c ? " " : "", c ? c : "", d ? " " : "", d ? d : ""); Say(line);
}
static void Need(bool right) { if (!right) ++g_faults; }
extern "C" void NotReached() { printf("FAIL a function of another row is called\n"); exit(1); }

// what is made must be ended once, at the same address
static void Make(const void* at, const char* name)
{
    int i = 0; while (i < 12 && g_made[i].at) ++i; if (i == 12) { printf("FAIL too many objects\n"); exit(1); }
    g_made[i].at = at; strcpy(g_made[i].name, name); Say("made", name);
}
static const char* Name(const void* at) { for (int i = 0; i < 12; ++i) if (g_made[i].at == at) return g_made[i].name; ++g_faults; return "?"; }
static void End(const void* at) { for (int i = 0; i < 12; ++i) if (g_made[i].at == at) { Say("ended", g_made[i].name); g_made[i].at = 0; return; } ++g_faults; Say("ended ?"); }

// the counted blocks: the last reference drops the data and frees the block
static void __fastcall Drop(void* data)
{
    for (int i = 0; i < g_infoCount; ++i) if (data == &g_infoState[i]) { Need(g_infos[i].count == 0 && g_infoState[i] == 1); g_infoState[i] = 2; Say("dropped"); return; }
    ++g_faults;
}
void __cdecl operator delete(void* p)
{
    for (int i = 0; i < g_infoCount; ++i) if (p == &g_infos[i]) { Need(g_infos[i].count == 0 && g_infoState[i] == 2); g_infoState[i] = 3; Say("freed"); return; }
    ++g_faults;
}
static SInfo* NewInfo()
{
    if (g_infoCount == 16) { printf("FAIL too many blocks\n"); exit(1); }
    SInfo* info = &g_infos[g_infoCount]; info->count = g_count; info->drop = Drop; info->data = &g_infoState[g_infoCount]; g_infoState[g_infoCount++] = 1; return info;
}

// CCharString: each one is made once and ended once
static const char* Text(const SString* s) { for (int i = 0; i < 16; ++i) if (g_strings[i] == s) return s->text; ++g_faults; return "?"; }
extern "C" SString* __fastcall MakeString(SString* self, int, const char* text, long length)
{
    Need(length == -1); int i = 0; while (i < 16 && g_strings[i]) ++i;
    if (i == 16) { printf("FAIL too many strings\n"); exit(1); }
    g_strings[i] = self; self->text = text; ++g_live; return self;
}
extern "C" void __fastcall EndString(SString* self)
{
    for (int i = 0; i < 16; ++i) if (g_strings[i] == self) { g_strings[i] = 0; --g_live; self->text = 0; return; }
    ++g_faults;
}
extern "C" bool __fastcall Terminating(SScript* self) { Need(self == &g_script); Say("check"); return ++g_checks == g_stop; }

// the handles and the movie: object 1, 2, ... in the order of their making
extern "C" SHandle* __fastcall MakeBase(SHandle* self) { char n[16]; sprintf(n, "object %d", ++g_objects); self->table = &g_entry; self->pointer = 0; self->data = &g_entry; self->info = (SInfo*)&g_entry; Make(self, n); return self; }
extern "C" void __fastcall EndBase(SHandle* self) { Need(self->table == &BaseTable && !self->data && !self->info); End(self); }
static const char* Handle(const SHandle* self) { Need(self->table == &HandleTable); return Name(self); }
extern "C" bool __fastcall HandleValid(const SHandle* self) { Handle(self); Need(!self->data && !self->info); return g_valid; }
extern "C" void __fastcall ReleaseHandle(SHandle* self) { Say("release", Handle(self)); }

// the cast, map<CCharString, handle>: its constructor is in the row's object and takes the head node from malloc
extern "C" SHandle* __fastcall FindCast(void** self, int, const SString* key) { Need((!g_cast || g_cast == self) && *self); g_cast = self; Say("cast", Text(key)); return &g_entry; }
extern "C" void __fastcall EndCast(void** self) { Need(g_cast && self == g_cast); free(*self); g_cast = 0; Say("cast is over"); }
extern "C" void __fastcall Cutscene(const SString* name, void** cast, void* flags, void* strings, bool skip, bool load) { Need(g_cast && cast == g_cast && !flags && !strings && !skip && load); Say("cutscene", Text(name)); }

// things: made by the game, each with a name
static const char* Thing(const SThing* thing) { return thing == &g_hero ? "hero" : thing == &g_script.me ? "me" : Name(thing); }
static SThing* NewThing(SThing* result, const char* name, bool counted)
{
    int i = 0; while (i < 12 && g_imps[i].name) ++i; if (i == 12) { printf("FAIL too many things\n"); exit(1); }
    g_imps[i].table = g_impSlots; g_imps[i].name = name; result->table = g_thingSlots; result->data = &g_imps[i]; result->info = counted ? NewInfo() : 0; Make(result, name); return result;
}
static SVector* __fastcall ImpPosition(SImp* self) { Need(self->table == g_impSlots); return &self->position; }
static const char* Place(const SVector* position) { if (position == &NullPosition) return "nowhere"; for (int i = 0; i < 12; ++i) if (position == &g_imps[i].position) return g_imps[i].name; ++g_faults; return "?"; }
extern "C" bool __fastcall Distance(const SThing* a, const SThing* b, float distance)
{
    char n[40]; sprintf(n, "%.9g", distance); bool yes = g_distance++ < g_near ? DISTANCE_BEFORE : !DISTANCE_BEFORE; Say("distance", Thing(a), Thing(b), n, yes ? "yes" : "no"); return yes;
}

// the game interface, by slot
static void __fastcall NewScriptFrame(SGame* self) { Need(self == &g_game); Say("frame"); ++g_frames; Frame(); }
static bool __fastcall StartScriptingEntity(SGame* self, int, const SThing* thing, SHandle* handle, int priority)
{
    Need(self == &g_game && priority == 4 && !handle->data && !handle->info); bool yes = g_grants++ >= g_start; Say("take", Thing(thing), Handle(handle), yes ? "yes" : "no");
    if (yes) { handle->data = &g_entry; handle->info = NewInfo(); } return yes;
}
static SThing* __fastcall GetHero(SGame* self) { Need(self == &g_game); return &g_hero; }
static void __fastcall StartMovieSequence(SGame* self, int, const SString* name, SHandle* movie)
{
    Need(self == &g_game && *Text(name) == 0 && movie->table == &MovieTable && !movie->data && !movie->info); Say("movie", Name(movie)); movie->data = &g_entry; movie->info = NewInfo();
}
static void __fastcall PauseAll(SGame* self, int, bool on) { Need(self == &g_game); Say("pause all", on ? "on" : "off"); }
'''
RUN=r'''
extern "C" void __fastcall Main(SScript* self);
#pragma comment(linker, "/alternatename:@Main@4=%s")

static int Fail(const char* what, int value) { printf("FAIL %%s %%d\n%%s", what, value, g_trace); return 1; }
static int Count(const char* text, const char* part) { int n = 0; for (const char* p = text; (p = strstr(p, part)) != 0; p += strlen(part)) ++n; return n; }
static void Run(int stop)
{
    g_length = g_faults = g_checks = g_distance = g_grants = g_frames = g_live = g_objects = g_infoCount = 0; g_trace[0] = 0; g_stop = stop; g_cast = 0;
    memset(g_strings, 0, sizeof g_strings); memset(g_made, 0, sizeof g_made); memset(g_imps, 0, sizeof g_imps); memset(g_infoState, 0, sizeof g_infoState);%s
    g_script.table = 0; g_script.game = &g_game; g_script.me.table = g_thingSlots; g_script.me.data = &g_meImp; g_script.me.info = 0; g_script.parent = g_parent; g_script.master = g_master;
    Main(&g_script);
}
// The trace that is wanted: the text up to check number stop (0: all of it); then what is made and not ended is ended, the last one first. An object with a counted block and one reference drops its data
// and frees the block before its own end.
static void Want(char* want, const char* whole, int stop)
{
    char names[12][48]; bool owns[12]; int n = 0, checks = 0; *want = 0; const char* p = whole; bool over = false;
    while (*p && !over)
    {
        char line[200]; int length = strchr(p, '\n') - p; memcpy(line, p, length); line[length] = 0; p += length + 1;
        if (!strncmp(line, "ended ", 6))
        {
            int i = n - 1; while (i >= 0 && strcmp(names[i], line + 6)) --i;
            if (i < 0) { printf("FAIL the test's own text: %%s\n", line); exit(1); }
            if (owns[i] && g_count == 1) strcat(want, "dropped\nfreed\n");
            for (--n; i < n; ++i) { strcpy(names[i], names[i + 1]); owns[i] = owns[i + 1]; }
        }
        strcat(strcat(want, line), "\n");
        if (!strncmp(line, "made ", 5)) { strcpy(names[n], line + 5); owns[n++] = strncmp(line + 5, "object", 6) ? COUNTED_THINGS : false; }
        const char* object = strstr(line, "object ");
        if (object && (!strncmp(line, "movie ", 6) || !strncmp(line, "take ", 5) && strstr(line, " yes"))) for (int i = 0; i < n; ++i) if (!strncmp(names[i], object, 8)) owns[i] = true;
        if (!strcmp(line, "check") && ++checks == stop) over = true;
    }
    if (over) while (n--) { if (owns[n] && g_count == 1) strcat(want, "dropped\nfreed\n"); strcat(strcat(strcat(want, "ended "), names[n]), "\n"); }
    else if (n) { printf("FAIL the test's own text: %%d objects stay\n", n); exit(1); }
}
static int Leftovers()
{
    if (g_faults || g_live || g_cast) return 1;
    for (int i = 0; i < 12; ++i) if (g_made[i].at) return 1;
    for (int k = 0; k < g_infoCount; ++k) if (g_count == 1 ? g_infoState[k] != 3 : g_infoState[k] != 1 || g_infos[k].count != g_count - 1) return 1;
    return 0;
}
static int Case(const char* whole)
{
    int checks = Count(whole, "check\n"); static char want[16384];
    for (int stop = 0; stop <= checks; ++stop)                                               // 0: the thread is not ended
    {
        unsigned char parent[sizeof g_parent], master[sizeof g_master]; memset(g_parent, 0, sizeof g_parent); memset(g_master, 0, sizeof g_master); Before();
        memcpy(parent, g_parent, sizeof parent); memcpy(master, g_master, sizeof master); Run(stop); Want(want, whole, stop);
        if (strcmp(g_trace, want)) { printf("wanted\n%%s\n", want); return Fail("trace, thread ended at check", stop); }
        if (Leftovers()) return Fail("a wrong argument or an object that stays", g_faults);
        After(parent, want);
        if (memcmp(parent, g_parent, sizeof parent) || memcmp(master, g_master, sizeof master)) return Fail("flags, thread ended at check", stop);
    }
    return 0;
}
'''
T={}
T['00d22880']=('?Main@CKG_ChiefBreakSiege@CQ_BreakSiegeScript@NScript@@EAEXXZ','''// Behaviour test for CKG_ChiefBreakSiege::Main 0x00D22880, linked with the row's object. Every call that the function makes on the game, the handles, the cast, the movie, the things and the
// script is written into a trace. Each case has the trace of the whole run; then the thread is ended at each of its checks in turn: the trace must stop there and what was made must be ended once.
''','#define DISTANCE_BEFORE true\n#define COUNTED_THINGS false\nstatic void Frame();\n',r'''static bool g_failed, g_succeeded, g_alive; static int g_talk, g_talks, g_busy, g_tasks;
static void Frame() { if (g_frames == g_open) g_parent[0x51] = 1; if (g_frames == g_end) g_parent[0x53] = 1; }
extern "C" const int AliveTable;
#pragma comment(linker, "/alternatename:_AliveTable=??_7CIsThingAlive@NScript@@6B@")
struct SPredicate { const void* table; SThing thing; };                                     // CIsThingAlive
extern "C" SThing* __fastcall CopyThing(SThing* self, int, const SThing* from) { *self = *from; char n[40]; sprintf(n, "copy of %s", Thing(from)); Make(self, n); return self; }
extern "C" void __fastcall EndThing(SThing* self) { End(self); self->data = 0; }
extern "C" void __fastcall SetPredicate(SScript* self, int, const SPredicate* predicate) { Need(self == &g_script && predicate->table == &AliveTable); Say("predicate", Name(&predicate->thing)); }
extern "C" SHandle* __fastcall AssignBase(SHandle* self, int, const SHandle* from) { Need(self == &g_entry); Say("into the cast", Handle(from)); return self; }
extern "C" void* __fastcall AssignPointer(void* self, int, const void* from) { Need(self == &g_entry.data); Say("its pointer too", Handle((const SHandle*)((const char*)from - 8))); return self; }
extern "C" bool __fastcall Performing(const SHandle* self) { Handle(self); bool yes = g_tasks++ < g_busy; Say("performs a task", yes ? "yes" : "no"); return yes; }
extern "C" void __fastcall MoveTo(SHandle* self, int, const SVector* position, float a, int type, bool b, bool c) { Need(a == 0 && type == 0 && !b && c); Say("move", Handle(self), "to", Place(position)); }
extern "C" void __fastcall ClearCommands(SHandle* self) { Say("clear", Handle(self)); }
static bool __fastcall TalkedTo(const SThing* self, int, const SString* name) { bool yes = ++g_talks == g_talk; Say("talked to", Thing(self), Text(name), yes ? "yes" : "no"); return yes; }
static bool __fastcall Alive(const SThing* self) { Say("alive", Thing(self), g_alive ? "yes" : "no"); return g_alive; }
static void __fastcall Pause(SGame* self, int, float time) { char n[20]; Need(self == &g_game); sprintf(n, "%.9g", time); Say("pause", n); }
static SThing* __fastcall GetThing(SGame* self, int, SThing* result, const SString* name) { Need(self == &g_game); NewThing(result, Text(name), false); if (g_nowhere) result->data = 0; return result; }
static void __fastcall Face(SGame* self, int, const SThing* who, const SThing* to, bool now) { Need(self == &g_game && !now); Say("face", Thing(who), Thing(to)); }
static long __fastcall Conversation(SGame* self, int, const SThing* who, bool a, bool b) { Need(self == &g_game && !a && !b); Say("conversation", Thing(who)); return 77; }
static void __fastcall AddPerson(SGame* self, int, long index, const SThing* who) { Need(self == &g_game && index == 77); Say("person", Thing(who)); }
static void __fastcall AddLine(SGame* self, int, long index, const SString* text, bool a, const SThing* who, const SThing* to) { Need(self == &g_game && index == 77 && !a); Say("line", Text(text), Thing(who), Thing(to)); }
static void __fastcall Sheathe(SGame* self) { Need(self == &g_game); Say("sheathe"); }
static void __fastcall FixCamera(SGame* self, int, bool on) { Need(self == &g_game); Say("fix camera", on ? "on" : "off"); }
static void __fastcall Killable(SGame* self, int, const SThing* who, bool a, bool b) { Need(self == &g_game && !a && !b); Say("not killable", Thing(who)); }
static void __fastcall NoCombo(SGame* self, int, const SThing* who, bool on) { Need(self == &g_game && !on); Say("no combo", Thing(who)); }
''',' g_talks = g_tasks = 0;',r'''static void Before() { g_parent[0x49] = g_failed; g_parent[0x48] = g_succeeded; }
static void After(unsigned char* parent, const char* want)
{
    int frames = Count(want, "frame\n"); if (g_open && frames >= g_open) parent[0x51] = 1; if (g_end && frames >= g_end) parent[0x53] = 1;
    if (strstr(want, "pause 1\n")) parent[0x4b] = 1;
    if (strstr(want, "not killable")) parent[0x54] = 1;
}
'''+RUN.split('static int Case')[1].join(['static int Case','']) if False else '',r'''
#define WAIT "frame\ncheck\n"
#define BEGIN "made copy of me\npredicate copy of me\nended copy of me\n" WAIT "made object 1\n"
#define TAKEN "check\nmade MB_ChiefHut\nmade ImprisonedBanditLeader\n"
#define FAR_AWAY "distance me MB_ChiefHut 2 yes\n"
#define HERE "distance me MB_ChiefHut 2 no\n"
#define SILENT "talked to me SCRIPT_NAME_HERO no\n"
#define TALK "talked to me SCRIPT_NAME_HERO yes\ncheck\nclear object 1\nface me hero\nconversation me\nperson hero\nline TEXT_QST_018_CHIEF_STOP_BOTHERING_ME_10 me hero\npause 3\n"
#define WALK(place) "performs a task no\ncheck\nmove object 1 to " place "\n"
#define SCENE(taken, name) "check\nmade object 2\ntake hero object 2 " taken "\nsheathe\ncast HERO\ninto the cast object 2\nits pointer too object 2\ncast CHIEF\ninto the cast object 1\nits pointer too object 1\n" \
    "made object 3\nmovie object 3\npause all on\nfix camera on\ncutscene " name "\nfix camera off\nrelease object 1\npause all off\nended object 3\ncast is over\nended object 2\n"
#define END "not killable me\nno combo me\nended ImprisonedBanditLeader\nended MB_ChiefHut\nended object 1\n"

static void Set(bool failed, bool succeeded, bool alive, int near_, int start, int open, int end, int talk, int busy, bool valid, unsigned long count, bool nowhere)
{
    g_failed = failed; g_succeeded = succeeded; g_alive = alive; g_near = near_; g_start = start; g_open = open; g_end = end; g_talk = talk; g_busy = busy; g_valid = valid; g_count = count; g_nowhere = nowhere;
}
int main()
{
    for (int i = 0; i < 700; ++i) g_slots[i] = (void*)NotReached;
    for (int k = 0; k < 79; ++k) g_thingSlots[k] = g_impSlots[k] = (void*)NotReached;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[70] = (void*)GetHero; g_slots[72] = (void*)GetThing; g_slots[130] = (void*)Sheathe; g_slots[364] = (void*)Conversation;
    g_slots[365] = (void*)AddPerson; g_slots[366] = (void*)AddLine; g_slots[370] = (void*)StartMovieSequence; g_slots[371] = (void*)FixCamera; g_slots[376] = (void*)Pause; g_slots[379] = (void*)PauseAll;
    g_slots[475] = (void*)Face; g_slots[517] = (void*)Killable; g_slots[526] = (void*)NoCombo; g_thingSlots[27] = (void*)TalkedTo; g_thingSlots[75] = (void*)Alive; g_impSlots[6] = (void*)ImpPosition;
    // let in at the third frame, one refusal, three rounds of the walk with one talk, then a wait for the end; the hero lives and the mission failed
    Set(true, true, true, 3, 1, 3, 9, 2, 1, false, 1, false);
    if (Case(BEGIN WAIT WAIT "check\npause 1\ntake me object 1 no\n" WAIT "take me object 1 yes\n" TAKEN FAR_AWAY WAIT "performs a task yes\n" SILENT FAR_AWAY WAIT WALK("MB_ChiefHut") TALK
        FAR_AWAY WAIT WALK("MB_ChiefHut") SILENT HERE "check\n" WAIT WAIT "check\nalive hero yes\n" SCENE("yes", "CS_BREAKSIEGE_DEFEAT") END)) return 1;
    // the end has begun before the walk is over; the hero is dead, so the failed mission does not count
    Set(true, true, false, 9, 0, 2, 4, 1, 0, true, 2, true);
    if (Case(BEGIN WAIT "check\npause 1\nrelease object 1\ntake me object 1 yes\n" TAKEN FAR_AWAY WAIT WALK("nowhere") TALK FAR_AWAY WAIT WALK("nowhere") SILENT FAR_AWAY "check\ncheck\nalive hero no\n"
        SCENE("yes", "CS_BREAKSIEGE_VICTORY") END)) return 1;
    // the end stands before the hero is let in: no walk; neither failed nor won: no scene
    Set(false, false, true, 9, 0, 0, 2, 0, 0, false, 1, false);
    if (Case(BEGIN WAIT "check\npause 1\ntake me object 1 yes\n" TAKEN FAR_AWAY "check\ncheck\nalive hero yes\n" END)) return 1;
    Set(false, true, true, 0, 0, 1, 2, 0, 0, false, 1, false);
    if (Case(BEGIN "check\npause 1\ntake me object 1 yes\n" TAKEN HERE "check\n" WAIT "check\nalive hero yes\n" SCENE("yes", "CS_BREAKSIEGE_VICTORY") END)) return 1;
    Set(true, false, true, 0, 0, 1, 1, 0, 0, false, 1, false);
    if (Case(BEGIN "check\npause 1\ntake me object 1 yes\n" TAKEN HERE "check\ncheck\nalive hero yes\n" SCENE("yes", "CS_BREAKSIEGE_DEFEAT") END)) return 1;
    printf("00d22880_TEST PASS\n");
    return 0;
}
''')
T['00d22880']=T['00d22880'][:5]+(r'''static void Before() { g_parent[0x49] = g_failed; g_parent[0x48] = g_succeeded; }
static void After(unsigned char* parent, const char* want)
{
    int frames = Count(want, "frame\n"); if (g_open && frames >= g_open) parent[0x51] = 1; if (g_end && frames >= g_end) parent[0x53] = 1;
    if (strstr(want, "pause 1\n")) parent[0x4b] = 1;
    if (strstr(want, "not killable")) parent[0x54] = 1;
}
''',)+T['00d22880'][6:]
T['00e96660']=('?Main@CM_HeroInsideHouse@CV_HauntedHouseScript@NScript@@EAEXXZ','''// Behaviour test for CM_HeroInsideHouse::Main 0x00E96660, linked with the row's object. Every call that the function makes on the game, the handle, the cast, the movie, the things and the
// script is written into a trace. Each case has the trace of the whole run; then the thread is ended at each of its checks in turn: the trace must stop there and what was made must be ended once.
''','#define DISTANCE_BEFORE false\n#define COUNTED_THINGS true\nstatic void Frame();\n',r'''static void Frame() { if (g_frames == g_open) g_parent[0x50] = 1; }
extern "C" const int ThingTable;
#pragma comment(linker, "/alternatename:_ThingTable=??_7CScriptThing@@6B@")
extern "C" void __fastcall EndClass(SThing* self) { Need(self->table == &ThingTable && !self->data && !self->info); End(self); }   // the end of ~CScriptThing, which is in the row's object
extern "C" SHandle* __fastcall AssignHandle(SHandle* self, int, const SHandle* from) { Need(self == &g_entry); Say("into the cast", Handle(from)); return self; }
extern "C" void __fastcall Bodyguards(unsigned char* self, int, SString a, SString b) { Need(self == g_parent); Say("bodyguards", Text(&a), Text(&b)); EndString(&b); EndString(&a); }
static SVector* __fastcall ThingPosition(SThing* self) { Say("position of", Thing(self)); return &self->data->position; }
static SThing* __fastcall GetThing(SGame* self, int, SThing* result, const SString* name) { Need(self == &g_game); NewThing(result, Text(name), true); if (g_nowhere && !strcmp(Text(name), "BarrierHere")) result->data = 0; return result; }
static void __fastcall OpenDoor(SGame* self, int, const SThing* door) { Need(self == &g_game); Say("open", Thing(door)); }
static void __fastcall SetDrawable(SGame* self, int, const SThing* thing, bool on) { Need(self == &g_game && !on); Say("hidden", Thing(thing)); }
static SThing* __fastcall CreateEffect(SGame* self, int, SThing* result, const SString* name, const SVector* position, const SString* bone, float angle, bool a, bool b)
{
    Need(self == &g_game && *Text(bone) == 0 && angle == 0 && !a && !b); Say("effect at", Place(position)); return NewThing(result, Text(name), true);
}
static SThing* __fastcall CreateBarrier(SGame* self, int, SThing* result, float radius, const SVector* position, const SVector* other, SString name)
{
    char n[20]; Need(self == &g_game && !other && *Text(&name) == 0); sprintf(n, "%.9g", radius); Say("barrier", n, "at", Place(position)); EndString(&name); return NewThing(result, "barrier", true);
}
static void __fastcall Teleporting(SGame* self, int, bool on) { Need(self == &g_game); Say("teleporting", on ? "on" : "off"); }
static void __fastcall RemoveThing(SGame* self, int, const SThing* thing, bool a, bool b) { Need(self == &g_game && !a && b); Say("remove", Thing(thing)); }
''','',r'''static void Before() { if (g_open == 0) g_parent[0x50] = 1; }
static void After(unsigned char* parent, const char* want)
{
    if (g_open && Count(want, "frame\n") >= g_open) parent[0x50] = 1;
    if (strstr(want, "cast is over")) parent[0x53] = 1;
}
''',r'''
#define WAIT "frame\ncheck\n"
#define BEGIN "made DoorToLock\nopen DoorToLock\nhidden DoorToLock\n"
#define FAR_AWAY "distance me hero 1 no\n" WAIT
#define HERE(place) "distance me hero 1 yes\ncheck\nmade BarrierHere\neffect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_01\neffect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_02\n" \
    "teleporting off\nbodyguards HH_BGuard1 HH_BGuard2\nmade M_ThePhysBarrier\nposition of M_ThePhysBarrier\nbarrier 8 at M_ThePhysBarrier\nmade barrier\nended M_ThePhysBarrier\nmade object 1\n"
#define BUSY "take hero object 1 no\n" WAIT
#define SCENE "take hero object 1 yes\ncheck\ncast HERO\ninto the cast object 1\nmade object 2\nmovie object 2\npause all on\ncutscene CS_HAUNTED_DOORCLOSES\npause all off\nended object 2\ncast is over\nended object 1\n"
#define END(place) "check\nteleporting on\nremove barrier\nremove DoorToLock\nremove NEW_RED_FORCEFIELD_IDLE_SMALL_01\nremove NEW_RED_FORCEFIELD_IDLE_SMALL_02\n" \
    "effect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_01_OFF\nended NEW_RED_FORCEFIELD_IDLE_SMALL_01_OFF\neffect at " place "\nmade NEW_RED_FORCEFIELD_IDLE_SMALL_02_OFF\nended NEW_RED_FORCEFIELD_IDLE_SMALL_02_OFF\n" \
    "ended barrier\nended NEW_RED_FORCEFIELD_IDLE_SMALL_02\nended NEW_RED_FORCEFIELD_IDLE_SMALL_01\nended BarrierHere\nended DoorToLock\n"

static void Set(int near_, int start, int open, bool valid, unsigned long count, bool nowhere) { g_near = near_; g_start = start; g_open = open; g_valid = valid; g_count = count; g_nowhere = nowhere; }
int main()
{
    for (int i = 0; i < 700; ++i) g_slots[i] = (void*)NotReached;
    for (int k = 0; k < 79; ++k) g_thingSlots[k] = g_impSlots[k] = (void*)NotReached;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[70] = (void*)GetHero; g_slots[72] = (void*)GetThing; g_slots[100] = (void*)CreateEffect; g_slots[105] = (void*)CreateBarrier;
    g_slots[108] = (void*)RemoveThing; g_slots[370] = (void*)StartMovieSequence; g_slots[379] = (void*)PauseAll; g_slots[425] = (void*)OpenDoor; g_slots[511] = (void*)SetDrawable; g_slots[565] = (void*)Teleporting;
    g_thingSlots[6] = (void*)ThingPosition; g_impSlots[6] = (void*)ImpPosition;
    Set(2, 1, 5, false, 1, false); if (Case(BEGIN FAR_AWAY FAR_AWAY HERE("BarrierHere") BUSY SCENE WAIT WAIT END("BarrierHere"))) return 1;
    Set(0, 0, 0, true, 2, true); if (Case(BEGIN HERE("nowhere") "release object 1\n" SCENE END("nowhere"))) return 1;
    Set(1, 3, 5, false, 1, true); if (Case(BEGIN FAR_AWAY HERE("nowhere") BUSY BUSY BUSY SCENE WAIT END("nowhere"))) return 1;
    printf("00e96660_TEST PASS\n");
    return 0;
}
''')
for a,(leaf,head,defs,extra,reset,flags,main) in T.items():
    und=[x for x in subprocess.run(['python3',os.environ['S']+'/cb1tmp/undef.py',L+'/v12/mw/obj/%s.obj'%a],capture_output=True,text=True).stdout.split()[2:]]
    alt=[]
    for s in und:
        t=SAME.get(s) or next((v for k,v in OWN[a].items() if s==k or (k[-1]=='@' and s.startswith(k))),None)
        if s[0]!='?' or s.startswith('??3@') or s.startswith('??_G'): continue
        alt.append((s,t or '_NotReached'))
    used={t for s,t in alt}; assert not [v for v in OWN[a].values() if v not in used],[v for v in OWN[a].values() if v not in used]
    A=''.join('#pragma comment(linker, "/alternatename:%s=%s")\n'%x for x in alt)
    c0,c1=RUN.split('static int Case(const char* whole)'); D=COMMON.replace('// the game interface, by slot',defs[defs.index('static void Frame'):]+'\n// the game interface, by slot',1).replace('\nstatic char g_trace','\n'+defs[:defs.index('static void Frame')]+'\nstatic char g_trace',1)
    open(N+a+'.cpp','w').write(head+D+extra+A+(c0%(leaf,reset))+flags+('static int Case(const char* whole)'+c1).replace('%%','%')+main)
