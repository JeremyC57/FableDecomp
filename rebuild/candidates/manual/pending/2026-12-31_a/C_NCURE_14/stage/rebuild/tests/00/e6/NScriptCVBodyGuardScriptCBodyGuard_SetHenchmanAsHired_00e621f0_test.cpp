// Links the row's object: CBodyGuard::SetHenchmanAsHired(hired). Hired: follows and helps the hero, changes to his faction, joins the list and the wages, and gets a health bar with the icon of his kind. Dismissed: all of that back; if his home
// map is not loaded he is made untouchable, taken under the script's control, sent home in a puff, and his kind is noted as gone with its timer at 0. The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Text { const char* Chars; };                                                    // a CCharString
struct Info { long Refs; void (__fastcall* Gone)(void*); void* Object; bool Shared, Deleted; };  // the count block of a thing's object
struct Thing { const void* Table; struct Body* Object; Info* Count; };                 // a CScriptThing
struct Body { void* const* Table; Body* Self; Info* None; float Pos[3]; };              // the object behind it; its own Self makes both answer the same way
struct Things { Thing *first, *last, *end; };
enum { BODIES = 24, INFOS = 512, LOG = 60000 };
static Body g_bodies[BODIES]; static Info g_infos[INFOS]; static int g_info = 0, g_gone_things = 0, g_texts = 0, g_ends = 0, g_end_at = 0, g_log = 0, g_found[8], g_word = 0; static char g_logs[2][LOG], *g_out = g_logs[0], g_words[256][200]; static bool g_model = false; static unsigned long g_random = 1;
static void Say(const char* form, ...) { if (g_log > LOG - 600) { CHECK(!"log too long"); return; } va_list v; va_start(v, form); g_log += std::vsprintf(g_out + g_log, form, v); va_end(v); g_out[g_log++] = '\n'; g_out[g_log] = 0; }
static int Any(int n) { g_random = g_random * 1103515245 + 12345; return (int)((g_random >> 16) % (unsigned)n); }
static long Reply(const char* name);                                                    // the test's answers, the same ones in both tellings
static bool End() { return ++g_ends >= g_end_at; }                                      // IsActiveThreadTerminating: from the wanted question on
static int g_me = 0; static float* g_vector = 0;                                       // for Reply: the thing asked, the place to fill
static int Id(const Thing* t) { return t->Object ? (int)(t->Object->Self - g_bodies) : -1; }
static void __fastcall BodyGone(void* object) { CHECK(object >= g_bodies && object < g_bodies + BODIES); ++g_gone_things; }
static void Make(Thing* to, int id);
static void Drop(const Thing* t) { Info* c = t->Count; if (c) { CHECK(!c->Deleted && c->Refs > 0); if (--c->Refs == 0) { c->Gone(c->Object); c->Deleted = true; } } }
static void DropText(const Text* t) { CHECK(t->Chars != 0); --g_texts; }
static void PutText(Text* to, const char* chars) { if (chars < g_words[0] || chars >= g_words[256]) to->Chars = chars; else { char* w = g_words[g_word++ % 256]; std::strcpy(w, chars); to->Chars = w; } ++g_texts; }
static const char* Join(const char* a, const char* b) { char* w = g_words[g_word++ % 256]; CHECK(std::strlen(a) + std::strlen(b) < 200); std::strcpy(w, a); std::strcat(w, b); return w; }
static void PutThings(Things* to, int n);
static void* const* ThingTable();
static void Make(Thing* to, int id)
{
    to->Table = ThingTable(); to->Object = id < 0 ? 0 : &g_bodies[id]; to->Count = 0; if (id < 0) return; CHECK(g_info < INFOS); Info* c = &g_infos[g_info++ % INFOS]; c->Shared = !g_model && g_info % 3 == 0; c->Refs = 1 + c->Shared; c->Gone = BodyGone; c->Object = to->Object; c->Deleted = false; to->Count = c;
}
struct Game { void* const* Table; }; extern Game g_game;
static void ClearThingBestEnemyTarget(int a0) { Say("ClearThingBestEnemyTarget(#%d)", a0); (void)Reply("ClearThingBestEnemyTarget"); }
static void __fastcall sClearThingBestEnemyTarget(void* self, int, const Thing* a0) { CHECK(self == &g_game); ClearThingBestEnemyTarget(Id(a0)); }
static void SetEntityAsRegionFollowing(int a0, int a1, bool a2) { Say("SetEntityAsRegionFollowing(#%d, #%d, %d)", a0, a1, a2); (void)Reply("SetEntityAsRegionFollowing"); }
static void __fastcall sSetEntityAsRegionFollowing(void* self, int, const Thing* a0, const Thing* a1, bool a2) { CHECK(self == &g_game); SetEntityAsRegionFollowing(Id(a0), Id(a1), a2); }
static int GetHero() { Say("GetHero()"); return (int)Reply("GetHero"); }
static Thing* __fastcall sGetHero(void* self, int) { CHECK(self == &g_game); static Thing held; held.Table = ThingTable(); int id = GetHero(); held.Object = id < 0 ? 0 : &g_bodies[id]; held.Count = 0; return &held; }
static void EntityFollowThing(int a0, int a1, float a2, bool a3) { Say("EntityFollowThing(#%d, #%d, %g, %d)", a0, a1, a2, a3); (void)Reply("EntityFollowThing"); }
static void __fastcall sEntityFollowThing(void* self, int, const Thing* a0, const Thing* a1, float a2, bool a3) { CHECK(self == &g_game); EntityFollowThing(Id(a0), Id(a1), a2, a3); }
static void EntitySetThingAsAllyOfThing(int a0, int a1) { Say("EntitySetThingAsAllyOfThing(#%d, #%d)", a0, a1); (void)Reply("EntitySetThingAsAllyOfThing"); }
static void __fastcall sEntitySetThingAsAllyOfThing(void* self, int, const Thing* a0, const Thing* a1) { CHECK(self == &g_game); EntitySetThingAsAllyOfThing(Id(a0), Id(a1)); }
static void EntitySetInFaction(int a0, const char* a1) { Say("EntitySetInFaction(#%d, %s)", a0, a1); (void)Reply("EntitySetInFaction"); }
static void __fastcall sEntitySetInFaction(void* self, int, const Thing* a0, const Text* a1) { CHECK(self == &g_game); EntitySetInFaction(Id(a0), a1->Chars); }
static void DisplayQuestInfo(bool a0) { Say("DisplayQuestInfo(%d)", a0); (void)Reply("DisplayQuestInfo"); }
static void __fastcall sDisplayQuestInfo(void* self, int, bool a0) { CHECK(self == &g_game); DisplayQuestInfo(a0); }
static long AddQuestInfoBarHealth(int a0, unsigned long a1, const char* a2, float a3) { Say("AddQuestInfoBarHealth(#%d, %08lx, %s, %g)", a0, a1, a2, a3); return Reply("AddQuestInfoBarHealth"); }
static long __fastcall sAddQuestInfoBarHealth(void* self, int, const Thing* a0, const unsigned long* a1, const Text* a2, float a3) { CHECK(self == &g_game); long r = AddQuestInfoBarHealth(Id(a0), *a1, a2->Chars, a3); return r; }
static void EntitySetAsAllowedToFollowHero(int a0, bool a1) { Say("EntitySetAsAllowedToFollowHero(#%d, %d)", a0, a1); (void)Reply("EntitySetAsAllowedToFollowHero"); }
static void __fastcall sEntitySetAsAllowedToFollowHero(void* self, int, const Thing* a0, bool a1) { CHECK(self == &g_game); EntitySetAsAllowedToFollowHero(Id(a0), a1); }
static void RemoveQuestInfoElement(long a0) { Say("RemoveQuestInfoElement(%ld)", a0); (void)Reply("RemoveQuestInfoElement"); }
static void __fastcall sRemoveQuestInfoElement(void* self, int, long a0) { CHECK(self == &g_game); RemoveQuestInfoElement(a0); }
static void EntityStopFollowing(int a0) { Say("EntityStopFollowing(#%d)", a0); (void)Reply("EntityStopFollowing"); }
static void __fastcall sEntityStopFollowing(void* self, int, const Thing* a0) { CHECK(self == &g_game); EntityStopFollowing(Id(a0)); }
static bool IsLevelLoaded(const char* a0) { Say("IsLevelLoaded(%s)", a0); return Reply("IsLevelLoaded") != 0; }
static bool __fastcall sIsLevelLoaded(void* self, int, const Text* a0) { CHECK(self == &g_game); bool r = IsLevelLoaded(a0->Chars); return r; }
static void EntitySetAsDamageable(int a0, bool a1) { Say("EntitySetAsDamageable(#%d, %d)", a0, a1); (void)Reply("EntitySetAsDamageable"); }
static void __fastcall sEntitySetAsDamageable(void* self, int, const Thing* a0, bool a1) { CHECK(self == &g_game); EntitySetAsDamageable(Id(a0), a1); }
static void EntitySetTargetable(int a0, bool a1) { Say("EntitySetTargetable(#%d, %d)", a0, a1); (void)Reply("EntitySetTargetable"); }
static void __fastcall sEntitySetTargetable(void* self, int, const Thing* a0, bool a1) { CHECK(self == &g_game); EntitySetTargetable(Id(a0), a1); }
static void SetIsPushableByHero(int a0, bool a1) { Say("SetIsPushableByHero(#%d, %d)", a0, a1); (void)Reply("SetIsPushableByHero"); }
static void __fastcall sSetIsPushableByHero(void* self, int, Thing a0, bool a1) { CHECK(self == &g_game); SetIsPushableByHero(Id(&a0), a1); Drop(&a0); }
static void SetIsThingForcePushable(int a0, bool a1) { Say("SetIsThingForcePushable(#%d, %d)", a0, a1); (void)Reply("SetIsThingForcePushable"); }
static void __fastcall sSetIsThingForcePushable(void* self, int, const Thing* a0, bool a1) { CHECK(self == &g_game); SetIsThingForcePushable(Id(a0), a1); }
static bool StartScriptingEntity(int a0, void* a1, long a2) { Say("StartScriptingEntity(#%d, *, %ld)", a0, a2); return Reply("StartScriptingEntity") != 0; }
static bool __fastcall sStartScriptingEntity(void* self, int, const Thing* a0, void* a1, long a2) { CHECK(self == &g_game); bool r = StartScriptingEntity(Id(a0), a1, a2); return r; }
static void NewScriptFrame() { Say("NewScriptFrame()"); (void)Reply("NewScriptFrame"); }
static void __fastcall sNewScriptFrame(void* self, int) { CHECK(self == &g_game); NewScriptFrame(); }
static int CreateEffect(const char* a0, const float* a1, const char* a2, float a3, bool a4, bool a5) { Say("CreateEffect(%s, (%g %g %g), %s, %g, %d, %d)", a0, a1[0], a1[1], a1[2], a2, a3, a4, a5); return (int)Reply("CreateEffect"); }
static Thing* __fastcall sCreateEffect(void* self, int, Thing* to, const Text* a0, const float* a1, const Text* a2, float a3, bool a4, bool a5) { CHECK(self == &g_game); Make(to, CreateEffect(a0->Chars, a1, a2->Chars, a3, a4, a5)); return to; }
static void SetTimer(long a0, long a1) { Say("SetTimer(%ld, %ld)", a0, a1); (void)Reply("SetTimer"); }
static void __fastcall sSetTimer(void* self, int, long a0, long a1) { CHECK(self == &g_game); SetTimer(a0, a1); }
static bool IsEqualTo(int me, int a0) { Say("IsEqualTo(#%d, #%d)", me, a0); g_me = me; return Reply("IsEqualTo") != 0; }
extern "C" bool __fastcall sIsEqualTo(Thing* self, int, const Thing* a0) { bool r = IsEqualTo(Id(self), Id(a0)); return r; }
static const char* GetHomeMapName(int me) { Say("GetHomeMapName(#%d)", me); g_me = me; return (const char*)Reply("GetHomeMapName"); }
extern "C" Text* __fastcall sGetHomeMapName(Thing* self, int, Text* to) { PutText(to, GetHomeMapName(Id(self))); return to; }
static const float* GetPos(int me) { Say("GetPos(#%d)", me); g_me = me; return (const float*)Reply("GetPos"); }
extern "C" const float* __fastcall sGetPos(Thing* self, int) { const float* r = GetPos(Id(self)); return r; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_thing_table[6] = (void*)sGetPos; g_thing_table[9] = (void*)sGetHomeMapName; g_thing_table[78] = (void*)sIsEqualTo; g_game_table[7] = (void*)sNewScriptFrame; g_game_table[8] = (void*)sStartScriptingEntity; g_game_table[11] = (void*)sIsLevelLoaded; g_game_table[70] = (void*)sGetHero; g_game_table[89] = (void*)sSetTimer; g_game_table[100] = (void*)sCreateEffect; g_game_table[229] = (void*)sEntityFollowThing; g_game_table[230] = (void*)sEntityStopFollowing; g_game_table[235] = (void*)sEntitySetAsAllowedToFollowHero; g_game_table[321] = (void*)sDisplayQuestInfo; g_game_table[325] = (void*)sAddQuestInfoBarHealth; g_game_table[338] = (void*)sRemoveQuestInfoElement; g_game_table[452] = (void*)sClearThingBestEnemyTarget; g_game_table[469] = (void*)sEntitySetTargetable; g_game_table[480] = (void*)sSetEntityAsRegionFollowing; g_game_table[516] = (void*)sEntitySetAsDamageable; g_game_table[599] = (void*)sEntitySetThingAsAllyOfThing; g_game_table[601] = (void*)sEntitySetInFaction; g_game_table[745] = (void*)sSetIsThingForcePushable; g_game_table[844] = (void*)sSetIsPushableByHero; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) {  g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" void __fastcall BaseGone(void*, int) { }
void __cdecl operator delete(void* p) { CHECK(p >= g_infos && p < g_infos + INFOS && ((Info*)p)->Refs == 0 && !((Info*)p)->Deleted); ((Info*)p)->Deleted = true; }
extern "C" Game* DstGame = &g_game;
extern "C" unsigned char* ScriptDef = 0;
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=@sIsEqualTo@12")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=@sGetHomeMapName@12")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=@sGetPos@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_DstGame")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_ScriptDef")
#define IS(s) (std::strcmp(name, s) == 0)
struct Parent { unsigned long a[18]; long Wages; unsigned long b[6]; Things List; unsigned long c; long Timers[4]; long Status[4]; unsigned long After; };
struct Guard { const void* Table; Game* TheGame; Thing Me; Parent* Class; void* Data; long Kind; long State; unsigned long a[5]; long Bar; unsigned long After; };
static Parent g_parent; static Guard g_guard; static unsigned char g_def[0x600]; static bool g_hired = false; static int g_kind = 0, g_men = 0, g_same = 0, g_row_men[8], g_row_count = 0; static long g_wages = 0, g_state = 0, g_bar = 0; static bool g_away = false;
extern "C" void* __fastcall ObjectMake(void* self, int) { return self; } extern "C" void __fastcall ObjectGone(void*, int) { } extern "C" bool __fastcall HandleValid(const void*, int) { return false; }
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@ObjectMake@8")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@ObjectGone@8")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@HandleValid@8")
static void Fade(int thing) { Say("FadeOutAndKill(#%d)", thing); }
extern "C" void __fastcall FadeOut(const Thing* thing, float time, bool a, bool b) { CHECK(time == 3.0f && a && b); Fade(Id(thing)); }
extern "C" Thing* __fastcall Erase(Things* self, int, Thing* at) { Thing* t; Drop(at); for (t = at; t + 1 != self->last; ++t) *t = t[1]; --self->last; return at; }
extern "C" void __fastcall Overflow(Things* self, int, Thing* at, const Thing* value, const void*, unsigned int n, bool at_end) { int i, m = self->last - self->first; CHECK(at == self->last && n == 1 && at_end && self->last == self->end); Thing* p = (Thing*)malloc((m + 1) * sizeof(Thing)); for (i = 0; i < m; ++i) p[i] = self->first[i]; p[m] = *value; if (value->Count) ++value->Count->Refs; free(self->first); self->first = p; self->last = self->end = p + m + 1; }
#pragma comment(linker, "/alternatename:?FadeOutAndKillEntity@@YIXABVCScriptThing@@M_N1@Z=@FadeOut@16")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEPAVCScriptThing@@PAV3@@Z=@Erase@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXPAVCScriptThing@@ABV3@ABU__false_type@2@I_N@Z=@Overflow@28")
extern "C" void __fastcall Row(Guard* self, int, bool hired);
#pragma comment(linker, "/alternatename:@Row@12=?SetHenchmanAsHired@CBodyGuard@CV_BodyGuardScript@NScript@@AAEX_N@Z")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Never")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Never")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Never")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Never")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Never")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Never")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Never")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_Never")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Never")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Never")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Never")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Never")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Never")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_g_nothing")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_g_nothing")
static long Reply(const char* name) { if (IS("GetHero")) return 5; if (IS("AddQuestInfoBarHealth")) return 88; if (IS("IsLevelLoaded")) return Any(2); if (IS("StartScriptingEntity")) return Any(3) == 0; if (IS("CreateEffect")) return Any(2) ? 9 : -1; if (IS("IsEqualTo")) return g_same-- == 0; if (IS("GetHomeMapName")) return (long)"HOME"; if (IS("GetPos")) return (long)g_bodies[g_me].Pos; return 0; }
static long Cost() { return g_kind == 0 || g_kind == 2 ? 100 : g_kind == 1 || g_kind == 3 ? 7 : 0; }
static void Told()
{
    int hero, i; g_state = g_bar = 0x5A5A5A5A; g_wages = 1000; g_away = false; if (End()) return;
    if (g_hired) {
        static const char* const icons[4] = { "HUD_QUEST_ICON_BODYGUARD_BAD_01", "HUD_QUEST_ICON_BODYGUARD_BAD_02", "HUD_QUEST_ICON_BODYGUARD_GOOD_01", "HUD_QUEST_ICON_BODYGUARD_GOOD_02" };
        g_state = 2; ClearThingBestEnemyTarget(3); hero = GetHero(); SetEntityAsRegionFollowing(hero, 3, true); hero = GetHero(); EntityFollowThing(3, hero, 1.0f, true); hero = GetHero(); EntitySetThingAsAllyOfThing(3, hero); EntitySetInFaction(3, "FACTION_HERO"); g_found[g_men++] = 3; g_wages += Cost(); DisplayQuestInfo(true); if (g_kind < 4) g_bar = AddQuestInfoBarHealth(3, 0xFF00FF00, icons[g_kind], 1.0f); return;
    }
    EntitySetAsAllowedToFollowHero(3, false); RemoveQuestInfoElement(0x5A5A5A5A); g_state = 1; ClearThingBestEnemyTarget(3); hero = GetHero(); SetEntityAsRegionFollowing(hero, 3, false); EntityStopFollowing(3); EntitySetInFaction(3, "FACTION_BODYGUARD");
    for (i = 0; i < g_men; ++i) if (IsEqualTo(3, g_found[i])) { for (--g_men; i < g_men; ++i) g_found[i] = g_found[i + 1]; break; } g_wages -= Cost(); bool there = IsLevelLoaded(GetHomeMapName(3)); if (End() || there) return;
    EntitySetAsDamageable(3, false); EntitySetTargetable(3, false); SetIsPushableByHero(3, false); SetIsThingForcePushable(3, false); while (!StartScriptingEntity(3, 0, 4)) { NewScriptFrame(); if (End()) return; } if (End()) return;
    const float* pos = GetPos(3); float above[3]; above[0] = pos[0]; above[1] = pos[1]; above[2] = pos[2] + 1; CreateEffect("HENCHMAN_WARP", above, "HenchmanWarp", 0.0f, false, false); SetTimer(300 + g_kind, 0); g_away = true; Fade(3);
}
static void Real()
{
    int i; NewHeap(); std::memset(&g_parent, 0x5A, sizeof(g_parent)); std::memset(&g_guard, 0x5A, sizeof(g_guard)); g_parent.Wages = 1000; for (i = 0; i < 4; ++i) g_parent.Timers[i] = 300 + i; int room = g_men + (g_kind & 1), men = g_men; g_parent.List.first = room ? (Thing*)malloc(room * sizeof(Thing)) : 0; g_parent.List.last = g_parent.List.first + men; g_parent.List.end = g_parent.List.first + room; for (i = 0; i < men; ++i) Make(&g_parent.List.first[i], g_found[i]);
    g_guard.TheGame = &g_game; Make(&g_guard.Me, 3); g_guard.Class = &g_parent; g_guard.Kind = g_kind; ScriptDef = g_def; *(long*)(g_def + 0x4A8) = 100; *(long*)(g_def + 0x4AC) = 7; Row(&g_guard, 0, g_hired); Drop(&g_guard.Me); g_row_count = g_parent.List.last - g_parent.List.first; for (i = 0; i < g_row_count; ++i) { g_row_men[i] = Id(&g_parent.List.first[i]); Drop(&g_parent.List.first[i]); } free(g_parent.List.first); CHECK(Live() == 0 && g_wrong == 0);
}
static void Men(unsigned long seed) { int i; g_men = seed % 6; g_same = seed / 6 % 7; for (i = 0; i < g_men; ++i) g_found[i] = 10 + i; }
int main()
{
    int end_at, i; unsigned long seed; Tables(); for (seed = 1; seed <= 1200; ++seed) for (end_at = 1; end_at < 8 && g_bad == 0; ++end_at) {
        g_kind = seed / 42 % 5; if (g_kind == 4 && seed % 2 == 0) g_kind = 3; g_hired = seed % 2 != 0; if (g_kind == 4) g_hired = true; Men(seed); Begin(false, end_at, seed); Real(); Same(); Men(seed); Begin(true, end_at, seed); Told(); Compare();
        CHECK(g_parent.Wages == g_wages && g_guard.State == g_state && g_guard.Bar == g_bar && g_row_count == g_men); for (i = 0; i < g_men; ++i) CHECK(g_row_men[i] == g_found[i]); for (i = 0; i < 4; ++i) CHECK(g_parent.Status[i] == (g_away && i == g_kind ? 1 : 0x5A5A5A5A)); CHECK(g_parent.c == 0x5A5A5A5A && g_parent.After == 0x5A5A5A5A && g_guard.After == 0x5A5A5A5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00e621f0_TEST PASS\n");
    return 0;
}
