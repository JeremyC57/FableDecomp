"""mktests.py: tests of the movie rows; the common part of stand-ins and the text of each row"""
import os
N=os.environ['L']+'/v12/mv/test/'
HANDLE='CScriptGameResourceObjectScriptedThingBase'; MAP='?$map@VCCharString@@V%s@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V%s@@@std@@@4@@std@@'%(HANDLE,HANDLE)
ALT=[('?Validate@CBaseObject@@UBEXXZ','_NotReached'),('??0CCharString@@QAE@PBDJ@Z','@MakeString@16'),('??1CCharString@@QAE@XZ','@EndString@4'),
('?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ','@Terminating@4'),('?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z','@Near@12'),
('??0%s@@QAE@XZ'%HANDLE,'@MakeHandle@4'),('??1%s@@UAE@XZ'%HANDLE,'@EndHandle@4'),('?IsValid@%s@@QBE_NXZ'%HANDLE,'@HandleValid@4'),('?Release@%s@@QAEXXZ'%HANDLE,'@ReleaseHandle@4'),
('??A%sQAEAAV%s@@ABVCCharString@@@Z'%(MAP,HANDLE),'@FindCast@12'),('??1%sQAE@XZ'%MAP,'@EndCast@4'),
('??4CBaseObject@@IAEAAV0@ABV0@@Z','@AssignBase@12'),('??4?$CCountedPointer@V%s@@@@QAEAAV0@ABV0@@Z'%HANDLE,'@AssignPointer@12'),
('??0CBaseObject@@IAE@XZ','@MakeBase@4'),('??1CBaseObject@@MAE@XZ','@EndBase@4'),
('?RunCutsceneMacro@@YIXABVCCharString@@AAV'+MAP+'PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z','@Cutscene@24'),
('?AddLogbookStoryEntry@@YIXJ@Z','@Story@4')]
COMMON=r'''#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SString { const char* text; };                                                      // CCharString
struct SThing { void** table; int id; void* info; };                                       // CScriptThing, 0xc bytes
struct SInfo { unsigned long count; void (__fastcall* drop)(void*); void* data; };         // CCPPointerInfo
struct SHandle { const void* table; void* pointer; void* data; SInfo* info; };             // the scripted handle and the movie, 0x10 bytes
struct SGame { void** table; };
struct SScript { void* table; SGame* game; SThing me; unsigned char* parent; unsigned char* master; };   // the entity script: Game +4, Me +8, ParentClass +0x14, PMasterData +0x18

static char g_trace[8192]; static int g_length, g_faults, g_checks, g_stop, g_distance, g_grants;
static int g_near, g_start; static bool g_valid; static unsigned long g_count;              // what the case asks for
static const SString* g_strings[16]; static int g_live;
static void* g_slots[700]; static void* g_thingSlots[79]; static SGame g_game = { g_slots };
static SThing g_hero = { g_thingSlots, 2, 0 }; static SHandle* g_handle; static SHandle* g_movie; static SHandle g_entry; static void** g_cast; static SInfo* g_info; static int g_movieData;
static unsigned char g_parent[0x58], g_master[0x64]; static SScript g_script;
extern "C" const int BaseTable; extern "C" const int MovieTable;                            // the two class tables that the row's object writes
#pragma comment(linker, "/alternatename:_BaseTable=??_7CScriptGameResourceObjectBase@@6B@")
#pragma comment(linker, "/alternatename:_MovieTable=??_7CScriptGameResourceObjectMovieBase@@6B@")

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

// the scripted handle of the hero
extern "C" SHandle* __fastcall MakeHandle(SHandle* self) { Need(!g_handle); g_handle = self; self->table = &g_entry; self->pointer = 0; self->data = 0; self->info = 0; Say("handle made"); return self; }
extern "C" void __fastcall EndHandle(SHandle* self) { Need(g_handle && self == g_handle); g_handle = 0; Say("handle ended"); }
extern "C" bool __fastcall HandleValid(const SHandle* self) { Need(g_handle && self == g_handle); return g_valid; }
extern "C" void __fastcall ReleaseHandle(SHandle* self) { Need(g_handle && self == g_handle); Say("handle released"); }
extern "C" SHandle* __fastcall AssignBase(SHandle* self, int, const SHandle* from) { Need(self == &g_entry && g_handle && from == g_handle); Say("hero into the cast"); return self; }
extern "C" void* __fastcall AssignPointer(void* self, int, const void* from) { Need(self == &g_entry.data && g_handle && from == &g_handle->data); Say("his pointer too"); return self; }

// the cast, map<CCharString, handle>: its constructor is in the row's object and takes the head node from malloc
extern "C" SHandle* __fastcall FindCast(void** self, int, const SString* key) { Need(!g_cast && *self); g_cast = self; Say("cast", Text(key)); return &g_entry; }
extern "C" void __fastcall EndCast(void** self) { Need(g_cast && self == g_cast); free(*self); g_cast = 0; Say("cast ended"); }

// the movie: constructor and destructor are expanded in the row, the release of the counted pointer is in its object
extern "C" SHandle* __fastcall MakeBase(SHandle* self) { Need(!g_movie); g_movie = self; self->data = self->info = (SInfo*)&g_entry; Say("movie made"); return self; }
extern "C" void __fastcall EndBase(SHandle* self) { Need(g_movie && self == g_movie && self->table == &BaseTable && !self->data && !self->info); g_movie = 0; Say("movie ended"); }
static void __fastcall DropMovie(void* data) { Need(data == &g_movieData && g_info && g_info->count == 0); Say("movie data dropped"); }
void __cdecl operator delete(void* p) { Need(g_info && p == g_info && g_info->count == 0); g_info = 0; }
extern "C" void __fastcall Cutscene(const SString* name, void** cast, void* flags, void* strings, bool skip, bool load) { Need(g_cast && cast == g_cast && !flags && !strings && !skip && load); Say("cutscene", Text(name)); }

extern "C" void __fastcall Story(long index) { char n[16]; sprintf(n, "%ld", index); Say("story", n); }
extern "C" bool __fastcall Near(const SThing* a, const SThing* b, float distance)
{
    char n[40]; sprintf(n, "%d %d %.9g", a->id, b->id, distance); bool yes = g_distance++ >= g_near; Say("near", n, yes ? "yes" : "no"); return yes;
}

// the game interface, by slot
static void __fastcall NewScriptFrame(SGame* self) { Need(self == &g_game); Say("frame"); }
static bool __fastcall StartScriptingEntity(SGame* self, int, const SThing* thing, SHandle* handle, int priority)
{
    Need(self == &g_game && thing == &g_hero && g_handle && handle == g_handle && priority == 4); bool yes = g_grants++ >= g_start; Say("take the hero", yes ? "yes" : "no"); return yes;
}
static SThing* __fastcall GetHero(SGame* self) { Need(self == &g_game); return &g_hero; }
static void __fastcall StartMovieSequence(SGame* self, int, const SString* name, SHandle* movie)
{
    Need(self == &g_game && *Text(name) == 0 && g_movie && movie == g_movie && movie->table == &MovieTable && !movie->data && !movie->info);
    static SInfo info; info.count = g_count; info.drop = DropMovie; info.data = &g_movieData; g_info = &info; movie->data = &g_movieData; movie->info = &info; Say("movie started");
}
static void __fastcall PauseAll(SGame* self, int, bool on) { Need(self == &g_game); Say("pause all", on ? "on" : "off"); }
static SString* __fastcall ActiveQuest(SGame* self, int, SString* result) { Need(self == &g_game); return MakeString(result, 0, "QUEST", -1); }
static void __fastcall Objective(SGame* self, int, const SString* a, const SString* b, const SString* c, const SString* d) { Need(self == &g_game); Say("objective", Text(a), Text(b), Text(c), Text(d)); }
static void __fastcall Message(SGame* self, int, const SString* text, const SString* sound, bool a, bool b) { Need(self == &g_game && *Text(sound) == 0 && a && b); Say("message", Text(text)); }
'''
RUN=r'''
extern "C" void __fastcall Main(SScript* self);
#pragma comment(linker, "/alternatename:@Main@4=%s")

static int Fail(const char* what, int value) { printf("FAIL %%s %%d\n%%s", what, value, g_trace); return 1; }
static int Count(const char* text, const char* part) { int n = 0; for (const char* p = text; (p = strstr(p, part)) != 0; p += strlen(part)) ++n; return n; }
static void Run(int stop)
{
    g_length = g_faults = g_checks = g_distance = g_grants = g_live = 0; g_trace[0] = 0; g_stop = stop; memset(g_strings, 0, sizeof g_strings); g_handle = g_movie = 0; g_cast = 0; g_info = 0;
    g_script.table = 0; g_script.game = &g_game; g_script.me.table = g_thingSlots; g_script.me.id = 1; g_script.me.info = 0; g_script.parent = g_parent; g_script.master = g_master;%s
    Main(&g_script);
}
'''
T={}
T['00d29db0']=('?Main@CMK_GHC_HERO3@CQ_EndGameScript@NScript@@EAEXXZ','''// Behaviour test for CMK_GHC_HERO3::Main 0x00D29DB0, linked with the row's object. Every call that the function makes on the game, the handle, the cast, the movie and the script is written
// into a trace. Each case has the trace of the whole run; then the thread is ended at each of its checks in turn: the trace must stop there, and what was made must be ended once.
''',r'''static void __fastcall FadeScreenIn(SGame* self) { Need(self == &g_game); Say("fade in"); }
static void __fastcall RemoveMarker(SGame* self, int, const SThing* thing) { Need(self == &g_game && thing == &g_script.me); Say("marker removed"); }
''','',r'''
#define FADE "fade in\n"
#define SPEAK "check\nmessage TEXT_QST_025_MOTHER_FIND_ABBEY_10\n"
#define GO "check\nobjective QUEST TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_02 HookCoast HookCoast\n"
#define FAR_AWAY "near 1 2 15 no\nframe\ncheck\n"
#define HERE "near 1 2 15 yes\ncheck\nhandle made\n"
#define BUSY "take the hero no\nframe\ncheck\n"
#define SCENE "take the hero yes\ncheck\ncast HERO\nhero into the cast\nhis pointer too\nmovie made\nmovie started\npause all on\ncutscene CS_GATEWAY_ABBEY\npause all off\n"
#define END "movie ended\ncast ended\nhandle ended\nstory 250\nmarker removed\nobjective QUEST TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_03 HeroGuildComplexInside HeroGuildComplexInside\n"

static int Case(bool spoken, bool seen, int near_, int start, bool valid, unsigned long count, const char* whole)
{
    int checks = Count(whole, "check\n"); g_near = near_; g_start = start; g_valid = valid; g_count = count;
    for (int stop = 0; stop <= checks; ++stop)                                               // 0: the thread is not ended
    {
        unsigned char parent[sizeof g_parent], master[sizeof g_master]; memset(g_parent, 0, sizeof g_parent); memset(g_master, 0, sizeof g_master); g_parent[0x53] = spoken; g_parent[0x50] = seen;
        memcpy(parent, g_parent, sizeof parent); memcpy(master, g_master, sizeof master); Run(stop);
        char want[4096]; strcpy(want, whole);
        if (stop) { char* p = want; for (int i = 0; i < stop; ++i) p = strstr(p, "check\n") + 6; *p = 0; if (strstr(want, "handle made")) strcat(want, "handle ended\n"); }
        if (strcmp(g_trace, want)) return Fail("trace, thread ended at check", stop);
        if (g_faults || g_live || g_handle || g_movie || g_cast) return Fail("a wrong argument or an object that stays", g_faults);
        if (strstr(want, "movie started") && (count == 1 ? g_info != 0 : !g_info || g_info->count != count - 1)) return Fail("references to the movie", g_info ? g_info->count : 0);
        if (strstr(want, "message")) parent[0x53] = 1;
        if (strstr(want, "story")) parent[0x50] = master[0x60] = 1;
        if (memcmp(parent, g_parent, sizeof parent) || memcmp(master, g_master, sizeof master)) return Fail("flags, thread ended at check", stop);
    }
    return 0;
}
int main()
{
    for (int i = 0; i < 700; ++i) g_slots[i] = (void*)NotReached;
    for (int k = 0; k < 79; ++k) g_thingSlots[k] = (void*)NotReached;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[70] = (void*)GetHero; g_slots[274] = (void*)Message; g_slots[296] = (void*)Objective; g_slots[352] = (void*)RemoveMarker;
    g_slots[370] = (void*)StartMovieSequence; g_slots[374] = (void*)FadeScreenIn; g_slots[379] = (void*)PauseAll; g_slots[655] = (void*)ActiveQuest;
    if (Case(false, false, 2, 1, false, 1, FADE SPEAK GO FAR_AWAY FAR_AWAY HERE BUSY SCENE "movie data dropped\n" END)) return 1;
    if (Case(true, false, 0, 0, true, 2, FADE GO HERE "handle released\n" SCENE END)) return 1;
    if (Case(true, false, 1, 3, false, 1, FADE GO FAR_AWAY HERE BUSY BUSY BUSY SCENE "movie data dropped\n" END)) return 1;
    if (Case(false, true, 0, 0, false, 1, FADE SPEAK) || Case(true, true, 0, 0, false, 1, FADE)) return 1;
    printf("00d29db0_TEST PASS\n");
    return 0;
}
''')
T['00d2a180']=('?Main@CMazeJournal@CQ_EndGameScript@NScript@@EAEXXZ','''// Behaviour test for CMazeJournal::Main 0x00D2A180, linked with the row's object. Every call that the function makes on the game, the handle, the cast, the movie and the script is written
// into a trace. Each case has the trace of a run up to its last check, where the thread ends; then the thread is ended at each earlier check in turn: the trace must stop there, and what was
// made must be ended once.
''',r'''static SThing* g_marker; static int g_uses, g_owned, g_clicks, g_wantUse, g_wantOwned, g_wantClick;   // the waits of the case count from 0 in each round
extern "C" void __fastcall EndThing(SThing* self) { Need(self->id == 3 || self->id == 4); if (self->id == 3) { Need(self == g_marker); g_marker = 0; } self->id = 0; Say("thing ended"); }
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@EndThing@4")
static SThing* __fastcall GetThing(SGame* self, int, SThing* result, const SString* name)
{
    Need(self == &g_game); bool marker = strcmp(Text(name), "MK_HCM_HERO1") == 0; Say("thing", Text(name)); result->table = g_thingSlots; result->id = marker ? 3 : 4; result->info = 0; if (marker) g_marker = result; return result;
}
static void __fastcall RemoveThing(SGame* self, int, const SThing* thing, bool a, bool b) { Need(self == &g_game && thing == &g_script.me && !a && !b); Say("removed"); }
static void __fastcall Pause(SGame* self, int, float time) { Need(self == &g_game && time == 2.0f); Say("pause"); }
static bool __fastcall UsedBy(const SThing* self, int, const SString* name) { Need(self == &g_script.me); bool yes = g_uses++ >= g_wantUse; if (yes) g_uses = 0; Say("used by", Text(name), yes ? "yes" : "no"); return yes; }
static void __fastcall SetDrawable(SGame* self, int, const SThing* thing, bool on) { Need(self == &g_game && thing == &g_script.me && !on); Say("hidden"); }
static void __fastcall GiveObject(SGame* self, int, const SString* name, long number, bool quiet) { Need(self == &g_game && number == -1 && !quiet); Say("give", Text(name)); }
static bool __fastcall HasObject(SGame* self, int, const SString* name, const SThing* owner) { Need(self == &g_game && owner == &g_hero); bool yes = g_owned++ >= g_wantOwned; if (yes) g_owned = 0; Say("has", Text(name), yes ? "yes" : "no"); return yes; }
static void __fastcall ShowInfo(SGame* self, int, const SString* text) { Need(self == &g_game); Say("info", Text(text)); }
static bool __fastcall Clicked(SGame* self) { Need(self == &g_game); bool yes = g_clicks++ >= g_wantClick; if (yes) g_clicks = 0; Say("clicked", yes ? "yes" : "no"); return yes; }
static void __fastcall Completed(SGame* self, int, const SString* quest, bool a, bool b, bool c) { Need(self == &g_game && a && !b && !c); Say("completed", Text(quest)); }
static void __fastcall SetUsable(SGame* self, int, const SThing* thing, bool on) { Need(self == &g_game && thing->id == 4 && on); Say("usable"); }
static void __fastcall ShowCards(SGame* self, int, bool on) { Need(self == &g_game && on); Say("quest cards"); }
static void __fastcall Deactivate(SGame* self, int, const SString* quest, unsigned long delay) { Need(self == &g_game && delay == 0); Say("deactivate", Text(quest)); }
''',' g_marker = 0; g_uses = g_owned = g_clicks = 0;',r'''
#define SPEAK "check\npause\nmessage TEXT_QST_025_MOTHER_IN_STRUGGLE_10\nthing MK_HCM_HERO1\n"
#define FAR_AWAY "near 3 2 5 no\nframe\ncheck\n"
#define HERE "near 3 2 5 yes\ncheck\nhandle made\n"
#define BUSY "take the hero no\nframe\ncheck\n"
#define SCENE "take the hero yes\ncheck\ncast HERO\nhero into the cast\nhis pointer too\nmovie made\nmovie started\npause all on\ncutscene CS_GATEWAY_MOTHER\npause all off\n"
#define END "movie ended\ncast ended\nhandle ended\nobjective QUEST TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_04 HeroGuildComplexInside HeroGuildComplexInside\nthing ended\n"
#define ROUND "check\n"
#define NOT_USED "used by SCRIPT_NAME_HERO no\nframe\ncheck\n"
#define GIVE "used by SCRIPT_NAME_HERO yes\ncheck\nhidden\ngive OBJECT_MAZE_JOURNAL\n"
#define NOT_YET "has OBJECT_MAZE_JOURNAL no\nframe\ncheck\n"
#define SHOW "has OBJECT_MAZE_JOURNAL yes\ncheck\ninfo TEXT_OBJECT_BOOKS_MAZE_JOURNAL\n"
#define NOT_CLICKED "clicked no\nframe\ncheck\n"
#define FINISH "clicked yes\ncheck\ncompleted QUEST\nthing MainGuildMap\nusable\nthing ended\nquest cards\ndeactivate QUEST\nstory 260\nframe\n"

static int Case(bool mother, int near_, int start, int use, int owned, int click, bool valid, unsigned long count, const char* whole)
{
    int checks = Count(whole, "check\n"); g_near = near_; g_start = start; g_wantUse = use; g_wantOwned = owned; g_wantClick = click; g_valid = valid; g_count = count;
    for (int stop = 1; stop <= checks; ++stop)
    {
        unsigned char parent[sizeof g_parent], master[sizeof g_master]; memset(g_parent, 0, sizeof g_parent); memset(g_master, 0, sizeof g_master); g_parent[0x50] = 1; g_parent[0x52] = mother;
        memcpy(parent, g_parent, sizeof parent); memcpy(master, g_master, sizeof master); Run(stop);
        char want[4096]; strcpy(want, whole); char* p = want; for (int i = 0; i < stop; ++i) p = strstr(p, "check\n") + 6; *p = 0;
        if (strstr(want, "handle made") && !strstr(want, "handle ended")) strcat(want, "handle ended\n");
        if (strstr(want, "MK_HCM_HERO1") && !strstr(want, "thing ended")) strcat(want, "thing ended\n");
        if (strcmp(g_trace, want)) return Fail("trace, thread ended at check", stop);
        if (g_faults || g_live || g_handle || g_movie || g_cast || g_marker) return Fail("a wrong argument or an object that stays", g_faults);
        if (strstr(want, "movie started") && (count == 1 ? g_info != 0 : !g_info || g_info->count != count - 1)) return Fail("references to the movie", g_info ? g_info->count : 0);
        if (strstr(want, "OBJECTIVE_04")) parent[0x52] = 1;
        if (memcmp(parent, g_parent, sizeof parent) || memcmp(master, g_master, sizeof master)) return Fail("flags, thread ended at check", stop);
    }
    return 0;
}
int main()
{
    for (int i = 0; i < 700; ++i) g_slots[i] = (void*)NotReached;
    for (int k = 0; k < 79; ++k) g_thingSlots[k] = (void*)NotReached;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[40] = (void*)Clicked; g_slots[70] = (void*)GetHero; g_slots[72] = (void*)GetThing; g_slots[108] = (void*)RemoveThing;
    g_slots[115] = (void*)ShowInfo; g_slots[121] = (void*)GiveObject; g_slots[184] = (void*)HasObject; g_slots[274] = (void*)Message; g_slots[281] = (void*)Deactivate; g_slots[288] = (void*)Completed;
    g_slots[296] = (void*)Objective; g_slots[370] = (void*)StartMovieSequence; g_slots[376] = (void*)Pause; g_slots[379] = (void*)PauseAll; g_slots[447] = (void*)SetUsable; g_slots[511] = (void*)SetDrawable;
    g_slots[544] = (void*)ShowCards; g_slots[655] = (void*)ActiveQuest; g_thingSlots[20] = (void*)UsedBy;
    if (Case(false, 2, 1, 1, 1, 1, false, 1, SPEAK FAR_AWAY FAR_AWAY HERE BUSY SCENE "movie data dropped\n" END ROUND NOT_USED GIVE NOT_YET SHOW NOT_CLICKED FINISH
        ROUND NOT_USED GIVE NOT_YET SHOW NOT_CLICKED FINISH ROUND)) return 1;
    if (Case(false, 0, 0, 0, 0, 0, true, 2, SPEAK HERE "handle released\n" SCENE END ROUND GIVE SHOW FINISH ROUND)) return 1;
    if (Case(true, 0, 0, 2, 2, 2, false, 1, ROUND NOT_USED NOT_USED GIVE NOT_YET NOT_YET SHOW NOT_CLICKED NOT_CLICKED FINISH ROUND)) return 1;
    memset(g_parent, 0, sizeof g_parent); Run(1);                                            // the abbey is not seen: the journal goes away
    if (strcmp(g_trace, "check\n") || g_faults) return Fail("before the abbey, thread ended", 1);
    Run(0); if (strcmp(g_trace, "check\nremoved\n") || g_faults || g_live) return Fail("before the abbey", 0);
    printf("00d2a180_TEST PASS\n");
    return 0;
}
''')
for a,(leaf,head,extra,reset,main) in T.items():
    alt=''.join('#pragma comment(linker, "/alternatename:%s=%s")\n'%x for x in ALT)
    open(N+a+'.cpp','w').write(head+COMMON+extra+alt+RUN%(leaf,reset)+main)
