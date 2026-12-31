// Links the row's object: CQ_GuildTrainingWoodsMeleeScript::CScorpionHome::Main(). Shows the beetle counter and starts a timer of 5; while the beetles are alive: without the stick and with the timer at its end the guild master says his line and the
// timer gets 8; the counter follows; below three beetles a new one is made at the furthest spawn place as long as some are left; with none left and none alive the two flags are set. The timer goes at every way out. The game interface, the things, the strings and the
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
static void NewScriptFrame() { Say("NewScriptFrame()"); (void)Reply("NewScriptFrame"); }
static void __fastcall sNewScriptFrame(void* self, int) { CHECK(self == &g_game); NewScriptFrame(); }
static long AddQuestInfoCounter(const char* a0, long a1, float a2) { Say("AddQuestInfoCounter(%s, %ld, %g)", a0, a1, a2); return Reply("AddQuestInfoCounter"); }
static long __fastcall sAddQuestInfoCounter(void* self, int, const Text* a0, long a1, float a2) { CHECK(self == &g_game); long r = AddQuestInfoCounter(a0->Chars, a1, a2); return r; }
static void DisplayQuestInfo(bool a0) { Say("DisplayQuestInfo(%d)", a0); (void)Reply("DisplayQuestInfo"); }
static void __fastcall sDisplayQuestInfo(void* self, int, bool a0) { CHECK(self == &g_game); DisplayQuestInfo(a0); }
static long GetAllThingsWithScriptName(const char* a0, int* a1) { Say("GetAllThingsWithScriptName(%s)", a0); return Reply("GetAllThingsWithScriptName"); }
static long __fastcall sGetAllThingsWithScriptName(void* self, int, const Text* a0, Things* a1) { CHECK(self == &g_game); long r = GetAllThingsWithScriptName(a0->Chars, g_found); PutThings(a1, r); return r; }
static void UpdateQuestInfoCounter(long a0, long a1, long a2) { Say("UpdateQuestInfoCounter(%ld, %ld, %ld)", a0, a1, a2); (void)Reply("UpdateQuestInfoCounter"); }
static void __fastcall sUpdateQuestInfoCounter(void* self, int, long a0, long a1, long a2) { CHECK(self == &g_game); UpdateQuestInfoCounter(a0, a1, a2); }
static int GetFurthestWithScriptName(int a0, const char* a1) { Say("GetFurthestWithScriptName(#%d, %s)", a0, a1); return (int)Reply("GetFurthestWithScriptName"); }
static Thing* __fastcall sGetFurthestWithScriptName(void* self, int, Thing* to, const Thing* a0, const Text* a1) { CHECK(self == &g_game); Make(to, GetFurthestWithScriptName(Id(a0), a1->Chars)); return to; }
static int GetHero() { Say("GetHero()"); return (int)Reply("GetHero"); }
static Thing* __fastcall sGetHero(void* self, int) { CHECK(self == &g_game); static Thing held; held.Table = ThingTable(); int id = GetHero(); held.Object = id < 0 ? 0 : &g_bodies[id]; held.Count = 0; return &held; }
static int CreateCreature(const char* a0, const float* a1, const char* a2, bool a3) { Say("CreateCreature(%s, (%g %g %g), %s, %d)", a0, a1[0], a1[1], a1[2], a2, a3); return (int)Reply("CreateCreature"); }
static Thing* __fastcall sCreateCreature(void* self, int, Thing* to, const Text* a0, const float* a1, const Text* a2, bool a3) { CHECK(self == &g_game); Make(to, CreateCreature(a0->Chars, a1, a2->Chars, a3)); return to; }
static void EntityAttachToScript(int a0, const char* a1) { Say("EntityAttachToScript(#%d, %s)", a0, a1); (void)Reply("EntityAttachToScript"); }
static void __fastcall sEntityAttachToScript(void* self, int, const Thing* a0, const Text* a1) { CHECK(self == &g_game); EntityAttachToScript(Id(a0), a1->Chars); }
static void RemoveQuestInfoElement(long a0) { Say("RemoveQuestInfoElement(%ld)", a0); (void)Reply("RemoveQuestInfoElement"); }
static void __fastcall sRemoveQuestInfoElement(void* self, int, long a0) { CHECK(self == &g_game); RemoveQuestInfoElement(a0); }
static long RegisterTimer() { Say("RegisterTimer()"); return Reply("RegisterTimer"); }
static long __fastcall sRegisterTimer(void* self, int) { CHECK(self == &g_game); long r = RegisterTimer(); return r; }
static void SetTimer(long a0, long a1) { Say("SetTimer(%ld, %ld)", a0, a1); (void)Reply("SetTimer"); }
static void __fastcall sSetTimer(void* self, int, long a0, long a1) { CHECK(self == &g_game); SetTimer(a0, a1); }
static long GetTimer(long a0) { Say("GetTimer(%ld)", a0); return Reply("GetTimer"); }
static long __fastcall sGetTimer(void* self, int, long a0) { CHECK(self == &g_game); long r = GetTimer(a0); return r; }
static void DeregisterTimer(long a0) { Say("DeregisterTimer(%ld)", a0); (void)Reply("DeregisterTimer"); }
static void __fastcall sDeregisterTimer(void* self, int, long a0) { CHECK(self == &g_game); DeregisterTimer(a0); }
static bool IsPlayerCarryingItemOfType(const char* a0) { Say("IsPlayerCarryingItemOfType(%s)", a0); return Reply("IsPlayerCarryingItemOfType") != 0; }
static bool __fastcall sIsPlayerCarryingItemOfType(void* self, int, const Text* a0) { CHECK(self == &g_game); bool r = IsPlayerCarryingItemOfType(a0->Chars); return r; }
static long AddNewConversation(int a0, bool a1, bool a2) { Say("AddNewConversation(#%d, %d, %d)", a0, a1, a2); return Reply("AddNewConversation"); }
static long __fastcall sAddNewConversation(void* self, int, const Thing* a0, bool a1, bool a2) { CHECK(self == &g_game); long r = AddNewConversation(Id(a0), a1, a2); return r; }
static void AddLineToConversation(long a0, const char* a1, bool a2, int a3, int a4) { Say("AddLineToConversation(%ld, %s, %d, #%d, #%d)", a0, a1, a2, a3, a4); (void)Reply("AddLineToConversation"); }
static void __fastcall sAddLineToConversation(void* self, int, long a0, const Text* a1, bool a2, const Thing* a3, const Thing* a4) { CHECK(self == &g_game); AddLineToConversation(a0, a1->Chars, a2, Id(a3), Id(a4)); }
static const float* GetPos(int me) { Say("GetPos(#%d)", me); g_me = me; return (const float*)Reply("GetPos"); }
static const float* __fastcall sGetPos(Thing* self, int) { const float* r = GetPos(Id(self)); return r; }
static void SetToKillOnLevelUnload(int me, bool a0) { Say("SetToKillOnLevelUnload(#%d, %d)", me, a0); g_me = me; (void)Reply("SetToKillOnLevelUnload"); }
static void __fastcall sSetToKillOnLevelUnload(Thing* self, int, bool a0) { SetToKillOnLevelUnload(Id(self), a0); }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_thing_table[6] = (void*)sGetPos; g_thing_table[70] = (void*)sSetToKillOnLevelUnload; g_game_table[7] = (void*)sNewScriptFrame; g_game_table[70] = (void*)sGetHero; g_game_table[75] = (void*)sGetAllThingsWithScriptName; g_game_table[78] = (void*)sGetFurthestWithScriptName; g_game_table[87] = (void*)sRegisterTimer; g_game_table[88] = (void*)sDeregisterTimer; g_game_table[89] = (void*)sSetTimer; g_game_table[90] = (void*)sGetTimer; g_game_table[91] = (void*)sCreateCreature; g_game_table[194] = (void*)sIsPlayerCarryingItemOfType; g_game_table[321] = (void*)sDisplayQuestInfo; g_game_table[327] = (void*)sAddQuestInfoCounter; g_game_table[335] = (void*)sUpdateQuestInfoCounter; g_game_table[338] = (void*)sRemoveQuestInfoElement; g_game_table[364] = (void*)sAddNewConversation; g_game_table[366] = (void*)sAddLineToConversation; g_game_table[465] = (void*)sEntityAttachToScript; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) { NewHeap(); g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); CHECK(Live() == 0 && g_wrong == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" void __fastcall BaseGone(void*, int) { }
extern "C" void* __fastcall PointerSet(Body** self, int, Body* const* other) { Thing* a = (Thing*)(self - 1); const Thing* b = (const Thing*)(other - 1); if (a->Count != b->Count) { Drop(a); a->Object = b->Object; a->Count = b->Count; if (a->Count) ++a->Count->Refs; } return self; }
void __cdecl operator delete(void* p) { CHECK(p >= g_infos && p < g_infos + INFOS && ((Info*)p)->Refs == 0 && !((Info*)p)->Deleted); ((Info*)p)->Deleted = true; }
extern "C" float NullCoord[3] = { -1, -2, -3 };
extern "C" Game* DstGame = &g_game;
extern "C" unsigned char* ScriptDef = 0;
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??4?$CCountedPointer@VCScriptThing@@@@QAEAAV0@ABV0@@Z=@PointerSet@12")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_NullCoord")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_DstGame")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_ScriptDef")
static unsigned char g_def[0x1000]; static int g_hero = 5;
struct Home { const void* Table; Game* TheGame; Thing Me; unsigned char* Class; unsigned char* Data; long Left; bool Hint; }; static Home g_home; static unsigned char g_class[0x80], g_data[0x100]; static long g_left = 0, g_beetles = 0; static int g_told_left = 0, g_told_state = 0;
extern "C" void __fastcall Row(Home* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?Main@CScorpionHome@CQ_GuildTrainingWoodsMeleeScript@NScript@@EAEXXZ")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Never")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Never")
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
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_g_nothing")
static bool g_alive = false, g_destroyed = false;
static long Reply(const char* name)
{
    int i, n; if (std::strcmp(name, "GetAllThingsWithScriptName") == 0) { n = Any(5); for (i = 0; i < n; ++i) g_found[i] = Any(BODIES); return n; } if (std::strcmp(name, "GetHero") == 0) return g_hero; if (std::strcmp(name, "AddQuestInfoCounter") == 0) return 99; if (std::strcmp(name, "RegisterTimer") == 0) return 44; if (std::strcmp(name, "AddNewConversation") == 0) return 55;
    if (std::strcmp(name, "GetFurthestWithScriptName") == 0 || std::strcmp(name, "CreateCreature") == 0) return Any(5) ? Any(BODIES) : -1; if (std::strcmp(name, "GetTimer") == 0) return Any(3) - 1; if (std::strcmp(name, "IsPlayerCarryingItemOfType") == 0) return Any(2);
    if (std::strcmp(name, "GetPos") == 0) return (long)g_bodies[Any(BODIES)].Pos; if (std::strcmp(name, "NewScriptFrame") == 0 && Any(20) == 0) { if (g_model) g_alive = false; else g_class[0x4B] = 0; } return 0;
}
static const float g_none[3] = { -1, -2, -3 };
static void Story(long counter)
{
    while (g_alive) {
        NewScriptFrame(); if (End()) return; if (!IsPlayerCarryingItemOfType("OBJECT_HERO_STICK") && GetTimer(44) <= 0) { if (End()) return; long talk = AddNewConversation(GetHero(), false, false); int second = GetHero(); AddLineToConversation(talk, "TEXT_QST_028_GUILDMASTER_PREMELEE_STICK_REPEAT", false, GetHero(), second); SetTimer(44, 8); }
        int n = GetAllThingsWithScriptName("GuildScorpions", g_found); UpdateQuestInfoCounter(counter, g_beetles - g_told_left - n, -1); if (n >= 3) continue; if (End()) return;
        if (n == 0 && g_told_left == 0) { if (End()) return; g_alive = false; g_destroyed = true; }
        else if (g_told_left > 0) { if (End()) return; int spawn = GetFurthestWithScriptName(GetHero(), "ScorpionSpawn"); int made = CreateCreature("CREATURE_GUILD_STAG_BEETLE", spawn < 0 ? g_none : GetPos(spawn), "GuildScorpions", false); if (made >= 0) SetToKillOnLevelUnload(made, false); EntityAttachToScript(made, "Q_GuildTrainingWoodsMelee"); --g_told_left; }
    }
    if (End()) return; RemoveQuestInfoElement(counter); DisplayQuestInfo(false);
}
static void Told() { g_alive = g_beetles != 6; g_destroyed = false; g_told_left = g_left; long counter = AddQuestInfoCounter("HUD_BEETLE_ICON", g_beetles, 1.0f); DisplayQuestInfo(true); RegisterTimer(); SetTimer(44, 5); Story(counter); DeregisterTimer(44); }
static void Real() { std::memset(g_class, 0x5A, sizeof(g_class)); std::memset(g_data, 0, sizeof(g_data)); g_class[0x4B] = g_beetles != 6; g_home.TheGame = &g_game; Make(&g_home.Me, 3); g_home.Class = g_class; g_home.Data = g_data; g_home.Left = g_left; ScriptDef = g_def; *(float*)(g_def + 0xF10) = (float)g_beetles; Row(&g_home, 0); Drop(&g_home.Me); }
int main()
{
    int end_at; unsigned long seed; Tables(); for (seed = 1; seed <= 60; ++seed) for (end_at = 1; end_at < 50 && g_bad == 0; ++end_at) { g_left = seed % 5; g_beetles = 5 + seed % 7; Begin(false, end_at, seed); Real(); Same(); Begin(true, end_at, seed); Told(); Compare(); CHECK(g_home.Left == g_told_left && (g_class[0x4B] != 0) == g_alive && (g_data[0x9C] != 0) == g_destroyed); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00d67270_TEST PASS\n");
    return 0;
}
