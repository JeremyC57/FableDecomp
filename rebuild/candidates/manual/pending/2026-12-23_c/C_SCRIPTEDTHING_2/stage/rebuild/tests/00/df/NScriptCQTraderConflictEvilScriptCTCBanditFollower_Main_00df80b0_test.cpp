// Behaviour test for 0x00DF80B0: NScript::CQ_TraderConflictEvilScript::CTC_BanditFollower::Main()
// It links the row's own object. The game interface, the bandit, the scripted handle's functions, the text class and CBaseObject are stand-ins of the test that write down every call with
// its arguments; the movie handle's counted block is real, and its release goes through operator delete, which the test defines itself. Expected from the code of Fable.exe.
// Every scenario runs once to its end and then once for each question "is the thread ending?", answered yes at that question: the calls up to there have to be the same, the movie has to be
// released and the game unpaused, and no handle, thing or text may be left.
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Counted { unsigned long count; void (__fastcall* release)(void*); void* data; };
struct Handle { void* table; void* pointers; void* data; Counted* info; };
struct Thing { void** table; void* data; Counted* info; };
struct Text { const char* text; };
struct Scenario { const char* loops; int questAt, startFails, speakFrames; float health; bool near_, attacked; const char* want; bool attackedAfter, warned, against; };   // loops: one letter for each turn of the main loop
static char g_trace[4000]; static int g_length; static const Scenario* g_s;
static int g_questions, g_stopAt, g_frames, g_turn, g_fails2, g_speaking, g_things, g_texts, g_bases, g_paused, g_movies, g_released, g_movieDeleted;
static Counted g_movieBlock; static void* g_gameTable[700]; static void** g_game = g_gameTable; static void* g_thingTable[80];
static unsigned char g_quest[0x80]; static struct { void* table; void** game; Thing me; unsigned char* quest; void* master; unsigned char warned, against; } g_self; static Thing g_hero, g_fighter;
static void Trace(const char* what) { int n = (int)strlen(what); if (g_length + n + 2 < (int)sizeof g_trace) { memcpy(g_trace + g_length, what, n); g_length += n; g_trace[g_length++] = ' '; g_trace[g_length] = 0; } }
extern "C" void Unused() { printf("a function was called that the row does not use\n"); ++g_fails; }
static char Turn() { return g_s->loops && g_turn > 0 && g_turn <= (int)strlen(g_s->loops) ? g_s->loops[g_turn - 1] : 0; }
static const char* Who(const Thing* t) { return t->data == &g_self ? "me" : t->data == &g_hero ? "hero" : t->data == &g_fighter ? "fighter" : t->data == &g_paused ? "actor" : "?"; }
static void __fastcall ReleaseMovie(void* data) { CHECK(data == &g_released && !g_released); ++g_released; }
void operator delete(void* block) { CHECK(block == &g_movieBlock && g_released == 1 && !g_movieBlock.count && !g_movieDeleted); ++g_movieDeleted; }
extern "C" Handle* __fastcall BaseConstruct(Handle* object, int) { object->table = 0; object->pointers = 0; ++g_bases; return object; }
extern "C" void __fastcall BaseDestroy(Handle*, int) { --g_bases; }
extern "C" Text* __fastcall TextConstruct(Text* object, int, const char* text, long length) { CHECK(length == -1); object->text = text; ++g_texts; return object; }
extern "C" void __fastcall TextDestroy(Text* object, int) { CHECK(object->text != 0); object->text = 0; --g_texts; }
extern "C" Thing* __fastcall ThingCopy(Thing* object, int, const Thing* other) { *object = *other; ++g_things; return object; }
extern "C" void __fastcall ThingDestroy(Thing* object, int) { CHECK(object->data != 0); object->data = 0; --g_things; }
extern "C" void __fastcall SetPredicate(void* entity, int, void** predicate) { CHECK(entity == &g_self && *predicate && ((Thing*)(predicate + 1))->data == &g_self); Trace("predicate"); }
extern "C" bool __fastcall Ending(void* entity, int) { CHECK(entity == &g_self); Trace("?"); return ++g_questions == g_stopAt; }
extern "C" bool __fastcall IsValid(Handle* handle, int) { Trace("valid"); return handle->data != 0; }
extern "C" void __fastcall ReleaseHandle(Handle* handle, int) { Trace("release"); handle->data = 0; }
extern "C" Thing* __fastcall ScriptThing(Handle* handle, int, Thing* out) { CHECK(handle->data == &g_paused); out->table = g_thingTable; out->data = &g_paused; out->info = 0; ++g_things; return out; }
extern "C" void __fastcall Speak(Handle* handle, int, const Thing* to, const char* text, int method, bool a, bool b, bool c)
{ CHECK(handle->data == &g_paused && to == &g_hero && method == 2 && !a && b && !c && !strcmp(text, "TEXT_QST_B12_OPENING_BANDIT_ON_SPEAK_TO")); Trace("speak"); g_speaking = g_s->speakFrames; }
extern "C" bool __fastcall Performing(Handle* handle, int) { CHECK(handle->data == &g_paused); return g_speaking-- > 0; }
extern "C" bool __fastcall Under(const Thing* a, const Thing* b, float distance) { CHECK(a == &g_self.me && distance == 15.0f); Trace("near"); Trace(Who(b)); return g_s->near_; }
#define GAME(name) CHECK(game == &g_game); Trace(name)
static void __fastcall Frame(void* game, int) { GAME("frame"); ++g_frames; if (g_frames > g_s->questAt) { ++g_turn; if (!Turn()) g_quest[0x68] = 1; if (g_s->attacked && g_turn == 2) g_quest[0x69] = 1; } if (g_frames == g_s->questAt) { g_quest[0x60] = 1; if (!g_s->loops) g_quest[0x68] = 1; } }
static Thing* __fastcall Hero(void* game, int) { CHECK(game == &g_game); return &g_hero; }
static Text* __fastcall QuestName(void* game, int, Text* out) { CHECK(game == &g_game); out->text = "QUEST"; ++g_texts; return out; }
static void __fastcall Attach(void* game, int, const Thing* t, const Text* n) { GAME("attach"); CHECK(t == &g_self.me && !strcmp(n->text, "QUEST")); }
static void __fastcall Faction(void* game, int, const Thing* t, const Text* n) { GAME("faction"); CHECK(t == &g_self.me && !strcmp(n->text, "FACTION_BANDITS_FRIENDLY")); }
static void __fastcall Marker(void* game, int, const Thing* t, const Text* n) { GAME("marker"); CHECK(t == &g_self.me && !strcmp(n->text, "HUD_ORB_GREEN_SMALL")); }
static void __fastcall Ally(void* game, int, const Thing* a, const Thing* b) { GAME("ally"); Trace(Who(a)); CHECK(a != b && (b == &g_hero || b == &g_self.me)); }
static void __fastcall NoAlly(void* game, int, const Thing* a, const Thing* b) { GAME("noally"); Trace(Who(a)); CHECK(a != b && (b == &g_hero || b == &g_self.me)); }
static void __fastcall Mirror(void* game, int, const Thing* t, bool m) { GAME("mirror"); CHECK(t == &g_self.me && !m); }
static void __fastcall Follow(void* game, int, const Thing* t, const Thing* l, float d, bool a) { GAME("follow"); CHECK(t == &g_self.me && l == &g_hero && d == 1.0f && a); }
static void __fastcall StopFollow(void* game, int, const Thing* t) { GAME("stop"); CHECK(t == &g_self.me); }
static long __fastcall Bar(void* game, int, const Thing* t, const unsigned char* c, const Text* n, float scale) { GAME("bar"); CHECK(t == &g_self.me && !c[0] && !c[1] && c[2] == 255 && c[3] == 255 && scale == 1.0f && !strcmp(n->text, "HUD_QUEST_ICON_BANDIT")); return 5; }
static float __fastcall Health(void* game, int, const Thing* t) { GAME("health"); CHECK(t->data == &g_paused); return g_s->health; }
static bool __fastcall Start(void* game, int, const Thing* t, Handle* h, int priority) { GAME("script"); CHECK(t == &g_self.me && priority == 4); if (g_fails2-- > 0) return false; h->data = &g_paused; return true; }
static void __fastcall Movie(void* game, int, const Text* n, Handle* m) { GAME("movie"); CHECK(!*n->text && !m->data && !m->info); g_movieBlock.count = 1; g_movieBlock.release = ReleaseMovie; g_movieBlock.data = &g_released; g_released = g_movieDeleted = 0; m->data = &g_movies; m->info = &g_movieBlock; ++g_movies; }
static void __fastcall Pause(void* game, int, bool p) { GAME(p ? "pause" : "unpause"); CHECK(g_paused == !p); g_paused = p; }
static long __fastcall Conversation(void* game, int, const Thing* t, bool a, bool b) { GAME("talk"); CHECK(t == &g_self.me && !a && !b); return 77; }
static void __fastcall Person(void* game, int, long c, const Thing* t) { GAME("person"); CHECK(c == 77 && t == &g_hero); }
static void __fastcall Line(void* game, int, long c, const Text* text, bool a, const Thing* s, const Thing* l)
{ GAME(!strcmp(text->text, "TEXT_QST_B12_BANDIT_FOLLOWER_ON_HIT_10") ? "warn" : !strcmp(text->text, "TEXT_QST_B12_BANDIT_FOLLOWER_SEEKING_REVENGE_10") ? "revenge" : "??"); CHECK(c == 77 && !a && s == &g_self.me && l == &g_hero); }
static void __fastcall Enemy(void* game, int, const Thing* t, const Thing* e) { GAME("enemy"); CHECK(t == &g_self.me && e == &g_hero); }
static Thing* __fastcall Nearest(void* game, int, Thing* out, const Thing* t, const Text* n) { GAME("nearest"); CHECK(t == &g_self.me && !strcmp(n->text, "TC_BanditFighter")); *out = g_fighter; ++g_things; return out; }
static void __fastcall Remove(void* game, int, const Thing* t, bool a, bool b) { GAME("remove"); CHECK(t == &g_self.me && !a && b); }
static bool IsHero(Thing* t, const Text* n) { CHECK(t == &g_self.me && !strcmp(n->text, "SCRIPT_NAME_HERO")); return true; }
// t: talked to; h: hit; s: hit by a special ability; l: by the healing one; anything else: nothing happens
static bool __fastcall Talked(Thing* t, int, const Text* n) { IsHero(t, n); Trace("t"); return Turn() == 't'; }
static bool __fastcall Hit(Thing* t, int, const Text* n) { IsHero(t, n); Trace("h"); return Turn() == 'h'; }
static bool __fastcall Special(Thing* t, int, const Text* n) { IsHero(t, n); Trace("s"); return Turn() == 's' || Turn() == 'l'; }
static bool __fastcall Healing(Thing* t, int, int ability, const Text* n) { IsHero(t, n); CHECK(ability == 14); Trace("l"); return Turn() == 'l'; }
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseDestroy@8")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingDestroy@8")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseConstruct@8")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=@Performing@8")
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
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=@Speak@32")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=@ScriptThing@12")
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
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@Under@12")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@ReleaseHandle@8")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@IsValid@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextConstruct@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextDestroy@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Ending@8")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Main@CTC_BanditFollower@CQ_TraderConflictEvilScript@NScript@@EAEXXZ")
static void Run(int stopAt)
{
    memset(g_quest, 0, sizeof g_quest); memset(&g_self, 0, sizeof g_self); g_self.game = &g_game ? (void**)&g_game : 0; g_self.quest = g_quest; g_self.me.table = g_thingTable; g_self.me.data = &g_self;
    g_hero.table = g_fighter.table = g_thingTable; g_hero.data = &g_hero; g_fighter.data = &g_fighter; g_trace[0] = 0;
    g_length = g_questions = g_frames = g_turn = g_speaking = g_things = g_texts = g_bases = g_paused = g_movies = g_released = g_movieDeleted = 0; g_stopAt = stopAt; g_fails2 = g_s->startFails;
    Function(&g_self);
    CHECK(!g_things && !g_texts && !g_bases && !g_paused && g_movieDeleted == (g_movies != 0));
}
#define HEAD "predicate frame ? attach faction marker ally me ally hero mirror "
#define SIDE "stop enemy noally me noally hero "
static const Scenario g_all[] = {
    { 0, 2, 0, 0, 1.0f, false, false, HEAD "frame ? ? follow bar ? remove " },   // the quest is over when it starts
    { "", 1, 0, 0, 1.0f, false, false, HEAD "? follow bar frame ? t h s ? remove " },
    { "", 3, 0, 0, 1.0f, false, false, HEAD "frame ? frame ? ? follow bar frame ? t h s ? remove " },
    { "t", 1, 0, 0, 1.0f, false, false, HEAD "? follow bar frame ? t ? valid script ? movie pause health speak ? unpause h s frame ? t h s ? remove " },
    { "t", 1, 2, 2, 1.0f, false, false, HEAD "? follow bar frame ? t ? valid script frame ? script frame ? script ? movie pause health speak frame ? frame ? ? unpause h s ? remove " },
    { "t", 1, 0, 3, 0.0f, false, false, HEAD "? follow bar frame ? t ? valid script ? movie pause health unpause h s frame ? t h s ? remove " },
    { "tt", 1, 0, 0, 1.0f, false, false, HEAD "? follow bar frame ? t ? valid script ? movie pause health speak ? unpause h s frame ? t ? valid release script ? movie pause health speak ? unpause h s frame ? t h s ? remove " },
    { "h", 1, 0, 0, 1.0f, false, false, HEAD "? follow bar frame ? t h ? ? talk person warn frame ? t h s ? remove ", false, true, false },
    { "sl", 1, 0, 0, 1.0f, false, false, HEAD "? follow bar frame ? t h s l ? ? talk person warn frame ? t h s l frame ? t h s ? remove ", false, true, false },
    { "hh.", 1, 0, 0, 1.0f, false, false, HEAD "? follow bar frame ? t h ? ? talk person warn frame ? t h ? ? nearest near fighter " SIDE "frame ? frame ? ? remove ", false, true, true },
    { "hh.", 1, 0, 0, 1.0f, true, false, HEAD "? follow bar frame ? t h ? ? talk person warn frame ? t h ? ? nearest near fighter ? " SIDE "frame ? frame ? ? remove ", true, true, true },
    { "...", 1, 0, 0, 1.0f, true, true, HEAD "? follow bar frame ? t h s frame ? t h s near hero ? talk person revenge " SIDE "frame ? frame ? ? remove ", true, false, true },
    { "...", 1, 0, 0, 1.0f, false, true, HEAD "? follow bar frame ? t h s frame ? t h s near hero frame ? t h s near hero frame ? t h s near hero ? remove ", true, false, false },
    { "hhh", 1, 0, 0, 1.0f, false, true, HEAD "? follow bar frame ? t h ? ? talk person warn frame ? t h ? near hero frame ? t h ? near hero frame ? t h s near hero ? remove ", true, true, false },
};
int main()
{
    int i; for (i = 0; i < 700; ++i) g_gameTable[i] = (void*)Unused; for (i = 0; i < 80; ++i) g_thingTable[i] = (void*)Unused;
    struct { int slot; void* function; } slots[] = { { 7, (void*)Frame }, { 8, (void*)Start }, { 70, (void*)Hero }, { 77, (void*)Nearest }, { 108, (void*)Remove }, { 229, (void*)Follow }, { 230, (void*)StopFollow }, { 238, (void*)Mirror },
        { 264, (void*)Health }, { 325, (void*)Bar }, { 350, (void*)Marker }, { 364, (void*)Conversation }, { 365, (void*)Person }, { 366, (void*)Line }, { 370, (void*)Movie }, { 379, (void*)Pause }, { 451, (void*)Enemy }, { 465, (void*)Attach },
        { 599, (void*)Ally }, { 600, (void*)NoAlly }, { 601, (void*)Faction }, { 655, (void*)QuestName } };
    for (i = 0; i < sizeof slots / sizeof *slots; ++i) g_gameTable[slots[i].slot] = slots[i].function;
    g_thingTable[27] = (void*)Talked; g_thingTable[21] = (void*)Hit; g_thingTable[42] = (void*)Special; g_thingTable[41] = (void*)Healing;
    for (int k = 0; k < sizeof g_all / sizeof *g_all; ++k)
    {
        static char full[sizeof g_trace]; g_s = &g_all[k]; Run(0); memcpy(full, g_trace, sizeof full); int questions = g_questions;
        CHECK(g_quest[0x60] == 1 && g_quest[0x68] == 1 && g_quest[0x69] == (g_s->attackedAfter ? 1 : 0) && g_self.warned == (g_s->warned ? 1 : 0) && g_self.against == (g_s->against ? 1 : 0));
        for (int b = 0; b < (int)sizeof g_quest; ++b) CHECK(b == 0x60 || b == 0x68 || b == 0x69 || !g_quest[b]);
        if (strcmp(full, g_s->want)) { CHECK(!"the calls"); printf("scenario %d\n  is   %s\n  want %s\n", k, full, g_s->want); }
        for (int n = 1; n <= questions; ++n)
        {
            Run(n); CHECK(g_questions == n); const char* at = full; for (int q = 0; q < n; ++at) if (*at == '?') ++q;
            int length = (int)(at + 1 - full); CHECK(!memcmp(full, g_trace, length)); const char* rest = g_trace + length;
            CHECK(!strcmp(rest, "") || !strcmp(rest, "unpause ")); int open = 0; for (const char* p = strstr(full, "pause "); p && p < at; p = strstr(p + 1, "pause ")) open += p[-1] == 'n' ? -1 : 1; CHECK(!strcmp(rest, open ? "unpause " : ""));
        }
    }
    printf(g_fails ? "00df80b0_TEST FAIL\n" : "00df80b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
