// Links the row's object: CQ_AmbushTradersScript::WatchForSpySpeechMarkers(spy). While the spy lives, each time his speech is asked for: seen by a sentry (not yet met, hero not near), near the hero (not yet met), or near a speech marker he says the
// next of five lines of that kind, then one by chance (not the last one twice, but for the sentry's); every kind sets the timer to its own time. The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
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
static void NewScriptFrame() { Say("NewScriptFrame()"); (void)Reply("NewScriptFrame"); }
static void __fastcall sNewScriptFrame(void* self, int) { CHECK(self == &g_game); NewScriptFrame(); }
static int GetNearestWithScriptName(int a0, const char* a1) { Say("GetNearestWithScriptName(#%d, %s)", a0, a1); return (int)Reply("GetNearestWithScriptName"); }
static Thing* __fastcall sGetNearestWithScriptName(void* self, int, Thing* to, const Thing* a0, const Text* a1) { CHECK(self == &g_game); Make(to, GetNearestWithScriptName(Id(a0), a1->Chars)); return to; }
static void SetTimer(long a0, long a1) { Say("SetTimer(%ld, %ld)", a0, a1); (void)Reply("SetTimer"); }
static void __fastcall sSetTimer(void* self, int, long a0, long a1) { CHECK(self == &g_game); SetTimer(a0, a1); }
static long AddNewConversation(int a0, bool a1, bool a2) { Say("AddNewConversation(#%d, %d, %d)", a0, a1, a2); return Reply("AddNewConversation"); }
static long __fastcall sAddNewConversation(void* self, int, const Thing* a0, bool a1, bool a2) { CHECK(self == &g_game); long r = AddNewConversation(Id(a0), a1, a2); return r; }
static void AddPersonToConversation(long a0, int a1) { Say("AddPersonToConversation(%ld, #%d)", a0, a1); (void)Reply("AddPersonToConversation"); }
static void __fastcall sAddPersonToConversation(void* self, int, long a0, const Thing* a1) { CHECK(self == &g_game); AddPersonToConversation(a0, Id(a1)); }
static void AddLineToConversation(long a0, const char* a1, bool a2, int a3, int a4) { Say("AddLineToConversation(%ld, %s, %d, #%d, #%d)", a0, a1, a2, a3, a4); (void)Reply("AddLineToConversation"); }
static void __fastcall sAddLineToConversation(void* self, int, long a0, const Text* a1, bool a2, const Thing* a3, const Thing* a4) { CHECK(self == &g_game); AddLineToConversation(a0, a1->Chars, a2, Id(a3), Id(a4)); }
static int GetHero() { Say("GetHero()"); return (int)Reply("GetHero"); }
static Thing* __fastcall sGetHero(void* self, int) { CHECK(self == &g_game); static Thing held; held.Table = ThingTable(); int id = GetHero(); held.Object = id < 0 ? 0 : &g_bodies[id]; held.Count = 0; return &held; }
static bool IsAlive(int me) { Say("IsAlive(#%d)", me); g_me = me; return Reply("IsAlive") != 0; }
static bool __fastcall sIsAlive(Thing* self, int) { bool r = IsAlive(Id(self)); return r; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_thing_table[75] = (void*)sIsAlive; g_game_table[7] = (void*)sNewScriptFrame; g_game_table[70] = (void*)sGetHero; g_game_table[77] = (void*)sGetNearestWithScriptName; g_game_table[89] = (void*)sSetTimer; g_game_table[364] = (void*)sAddNewConversation; g_game_table[365] = (void*)sAddPersonToConversation; g_game_table[366] = (void*)sAddLineToConversation; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) {  g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" Text* __fastcall TextEmpty(Text* self, int) { PutText(self, ""); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" const Text* __fastcall TextSet(Text* self, int, const Text* other) { DropText(self); PutText(self, other->Chars); return self; }
extern "C" void __fastcall BaseGone(void*, int) { }
void __cdecl operator delete(void* p) { CHECK(p >= g_infos && p < g_infos + INFOS && ((Info*)p)->Refs == 0 && !((Info*)p)->Deleted); ((Info*)p)->Deleted = true; }
extern "C" Game* DstGame = &g_game;
extern "C" unsigned char* ScriptDef = 0;
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@TextEmpty@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@TextSet@12")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_DstGame")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_ScriptDef")
#define IS(s) (std::strcmp(name, s) == 0)
struct Script { unsigned long a[16]; Game* TheGame; void* Data; unsigned char Flags[0x30]; long Count, NearCount, SentryCount; unsigned long c[7]; long Timer, Last; unsigned long d[38]; Text Lines[30]; unsigned long After; }; static Script g_script; static unsigned char g_def[0x1000]; static bool g_seen = false, g_met = false, g_near = false, g_told_ask = false; static long g_counts[4], g_start[4]; static char g_lines[30][8];
extern "C" int __cdecl rand() { Say("rand"); return Any(1000); }
static bool Under(int a, int b) { Say("Under(#%d, #%d)", a, b); return Any(3) != 0; }
extern "C" bool __fastcall IsUnder(const Thing* a, const Thing* b, float distance) { CHECK(distance == 12.5f); return Under(Id(a), Id(b)); }
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@IsUnder@12")
extern "C" void __fastcall Row(Script* self, int, Thing spy);
#pragma comment(linker, "/alternatename:@Row@20=?WatchForSpySpeechMarkers@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Never")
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
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_g_nothing")
static bool* Ask() { return g_model ? &g_told_ask : (bool*)&g_script.Flags[0x21]; }
static long Reply(const char* name) { if (IS("NewScriptFrame")) { if (Any(2)) *Ask() = true; return 0; } if (IS("GetNearestWithScriptName")) return Any(5) ? 9 + Any(3) : -1; if (IS("AddNewConversation")) return 55; if (IS("GetHero")) return 5; if (IS("IsAlive")) return Any(30) != 0; return 0; }
static bool Talk(const char* line, long* count) { if (IsAlive(3)) { if (End()) return false; long talk = AddNewConversation(3, false, false); AddPersonToConversation(talk, GetHero()); int hero = GetHero(); AddLineToConversation(talk, line, false, 3, hero); if (count) ++*count; } return true; }
static bool Chance(int set) { long i; for (;;) { if (End()) return false; i = rand() % 5; if (i != g_counts[3]) break; NewScriptFrame(); } if (End()) return false; g_counts[3] = i; if (End()) return false; return Talk(g_lines[set + i], 0); }
static void Told()
{
    int i; for (i = 0; i < 4; ++i) g_counts[i] = g_start[i]; g_told_ask = false;
    for (;;) {
        if (End()) return; while (!g_told_ask && IsAlive(3)) { NewScriptFrame(); if (End()) return; } if (End()) return; if (!IsAlive(3)) { if (End()) return; break; } int marker = GetNearestWithScriptName(3, "M_AT_EntitySpeech"); if (End()) return;
        if (g_seen && !g_met && !g_near) { SetTimer(77, 1000); if (End()) return; if (g_counts[2] < 5) { if (!Talk(g_lines[20 + g_counts[2]], &g_counts[2])) return; } else if (!Talk(g_lines[25 + rand() % 5], 0)) return; }
        else if (g_near && !g_met) { SetTimer(77, 2000); if (End()) return; if (g_counts[1] < 5) { if (!Talk(g_lines[10 + g_counts[1]], &g_counts[1])) return; } else if (!Chance(15)) return; }
        else if (Under(3, marker)) { if (End()) return; if (End()) return; if (g_counts[0] < 5) { if (!Talk(g_lines[g_counts[0]], &g_counts[0])) return; } else if (!Chance(5)) return; SetTimer(77, 3000); }
        else { if (End()) return; SetTimer(77, 4000); }
        g_told_ask = false; NewScriptFrame();
    }
    End();
}
static void Real()
{
    int i; std::memset(&g_script, 0x5A, sizeof(g_script)); g_script.TheGame = &g_game; g_script.Flags[0x12] = g_seen; g_script.Flags[0x15] = g_near; g_script.Flags[0x17] = g_met; g_script.Flags[0x21] = 0; g_script.Count = g_start[0]; g_script.NearCount = g_start[1]; g_script.SentryCount = g_start[2]; g_script.Last = g_start[3]; g_script.Timer = 77; for (i = 0; i < 30; ++i) { std::sprintf(g_lines[i], "line%d", i); g_script.Lines[i].Chars = g_lines[i]; }
    ScriptDef = g_def; *(long*)(g_def + 0xA58) = 1000; *(long*)(g_def + 0xA4C) = 2000; *(long*)(g_def + 0xA50) = 3000; *(long*)(g_def + 0xA54) = 4000; *(float*)(g_def + 0xA40) = 12.5f; Thing spy; Make(&spy, 3); Row(&g_script, 0, spy);
}
int main()
{
    int end_at; unsigned long seed; Tables(); for (seed = 1; seed <= 160; ++seed) for (end_at = 1; end_at < 60 && g_bad == 0; ++end_at) { g_seen = seed % 2 != 0; g_near = seed / 2 % 2 != 0; g_met = seed % 5 == 0; g_start[0] = seed % 7; g_start[1] = seed % 6; g_start[2] = seed / 4 % 7; g_start[3] = seed % 5; Begin(false, end_at, seed); Real(); Same(); Begin(true, end_at, seed); Told(); Compare(); CHECK(g_script.Count == g_counts[0] && g_script.NearCount == g_counts[1] && g_script.SentryCount == g_counts[2] && g_script.Last == g_counts[3] && (g_script.Flags[0x21] != 0) == g_told_ask && g_script.After == 0x5A5A5A5A); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f0ef60_TEST PASS\n");
    return 0;
}
