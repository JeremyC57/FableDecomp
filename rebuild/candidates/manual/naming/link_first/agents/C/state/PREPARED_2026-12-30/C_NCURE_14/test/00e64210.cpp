// Links the row's object: CKickedChicken::Main(). Measures the arena's distance lines, waits until the chicken lands (its strike position; a kicked one cries) or the hero is over the foul line (band -1). For a fair landing the sector is the last of
// the three between neighbouring angle markers that holds its direction, and the band 0 to 4 counts the distance lines it is behind. Then the chicken is taken under the script's control. The game interface, the things, the strings and the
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
static int GetThingWithScriptName(const char* a0) { Say("GetThingWithScriptName(%s)", a0); return (int)Reply("GetThingWithScriptName"); }
static Thing* __fastcall sGetThingWithScriptName(void* self, int, Thing* to, const Text* a0) { CHECK(self == &g_game); Make(to, GetThingWithScriptName(a0->Chars)); return to; }
static void NewScriptFrame() { Say("NewScriptFrame()"); (void)Reply("NewScriptFrame"); }
static void __fastcall sNewScriptFrame(void* self, int) { CHECK(self == &g_game); NewScriptFrame(); }
static long PlaySoundOnThing(int a0, const char* a1) { Say("PlaySoundOnThing(#%d, %s)", a0, a1); return Reply("PlaySoundOnThing"); }
static long __fastcall sPlaySoundOnThing(void* self, int, const Thing* a0, const Text* a1) { CHECK(self == &g_game); long r = PlaySoundOnThing(Id(a0), a1->Chars); return r; }
static int GetHero() { Say("GetHero()"); return (int)Reply("GetHero"); }
static Thing* __fastcall sGetHero(void* self, int) { CHECK(self == &g_game); static Thing held; held.Table = ThingTable(); int id = GetHero(); held.Object = id < 0 ? 0 : &g_bodies[id]; held.Count = 0; return &held; }
static bool EntityGetShotStrikePos(int a0, float* a1) { Say("EntityGetShotStrikePos(#%d)", a0); g_vector = a1; return Reply("EntityGetShotStrikePos") != 0; }
static bool __fastcall sEntityGetShotStrikePos(void* self, int, const Thing* a0, float* a1) { CHECK(self == &g_game); bool r = EntityGetShotStrikePos(Id(a0), a1); return r; }
static bool StartScriptingEntity(int a0, void* a1, long a2) { Say("StartScriptingEntity(#%d, *, %ld)", a0, a2); return Reply("StartScriptingEntity") != 0; }
static bool __fastcall sStartScriptingEntity(void* self, int, const Thing* a0, void* a1, long a2) { CHECK(self == &g_game); bool r = StartScriptingEntity(Id(a0), a1, a2); return r; }
static const float* GetPos(int me) { Say("GetPos(#%d)", me); g_me = me; return (const float*)Reply("GetPos"); }
static const float* __fastcall sGetPos(Thing* self, int) { const float* r = GetPos(Id(self)); return r; }
static bool MsgIsKicked(int me) { Say("MsgIsKicked(#%d)", me); g_me = me; return Reply("MsgIsKicked") != 0; }
extern "C" bool __fastcall sMsgIsKicked(Thing* self, int) { bool r = MsgIsKicked(Id(self)); return r; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_thing_table[6] = (void*)sGetPos; g_thing_table[60] = (void*)sMsgIsKicked; g_game_table[7] = (void*)sNewScriptFrame; g_game_table[8] = (void*)sStartScriptingEntity; g_game_table[70] = (void*)sGetHero; g_game_table[72] = (void*)sGetThingWithScriptName; g_game_table[455] = (void*)sEntityGetShotStrikePos; g_game_table[690] = (void*)sPlaySoundOnThing; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) {  g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" Text* __fastcall JoinLeft(Text* to, const char* a, const Text* b) { PutText(to, Join(a, b->Chars)); return to; }
extern "C" Text* __fastcall Number(Text* to, long value) { char t[16]; std::sprintf(t, "%ld", value); PutText(to, Join(t, "")); return to; }
extern "C" void __fastcall BaseGone(void*, int) { }
extern "C" void __fastcall ThingsGone(Things* self, int) { Thing* t; for (t = self->first; t != self->last; ++t) Drop(t); free(self->first); }
void __cdecl operator delete(void* p) { CHECK(p >= g_infos && p < g_infos + INFOS && ((Info*)p)->Refs == 0 && !((Info*)p)->Deleted); ((Info*)p)->Deleted = true; }
extern "C" float NullCoord[3] = { -1, -2, -3 };
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=@sMsgIsKicked@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@JoinLeft@12")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@Number@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??1?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@XZ=@ThingsGone@8")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_NullCoord")
#define IS(s) (std::strcmp(name, s) == 0)
#include <cmath>
struct Handle { const void* Table; unsigned long a; void* Object; unsigned long b; }; struct Parent { unsigned long a[18]; bool Landed; unsigned char b[3]; long Sector, Band; unsigned long c[7]; Handle Chicken; unsigned long After; };
struct Chicken { const void* Table; Game* TheGame; Thing Me; Parent* Class; void* Data; }; static Parent g_parent; static Chicken g_chicken; static long g_sector = 0, g_band = 0; static bool g_landed = false, g_had = false, g_told_had = false; static float g_strike[3];
extern "C" int __cdecl rand() { Say("rand"); return Any(1000); }
static float Between(int a, int b) { Say("Between(#%d, #%d)", a, b); return (float)(10 + Any(40)); }
extern "C" float __fastcall Things2(const Thing* a, const Thing* b) { return Between(Id(a), Id(b)); }
static float Away(int a, const float* p) { Say("Away(#%d, %g %g %g)", a, p[0], p[1], p[2]); return (float)(5 + Any(50)); }
extern "C" float __fastcall ThingAway(const Thing* a, const float* p) { return Away(Id(a), p); }
extern "C" float* __fastcall Unit(float* v, int) { double l = std::sqrt((double)v[0] * v[0] + (double)v[1] * v[1] + (double)v[2] * v[2]); int i; if (l > 0) for (i = 0; i < 3; ++i) v[i] = (float)(v[i] / l); return v; }
extern "C" void __fastcall Turn(float* v, int, const float* axis, float turns) { CHECK(axis[0] == 0 && axis[1] == 0 && axis[2] == 1 && v[2] == 0 && turns >= 0 && turns <= 0.25f); double c = std::cos(turns * 6.283185307), s = std::sin(turns * 6.283185307), x = v[0], y = v[1]; v[0] = (float)(x * c - y * s); v[1] = (float)(x * s + y * c); }
extern "C" bool __fastcall HandleValid(const Handle* self, int) { return self->Object != 0; } extern "C" void __fastcall HandleLetGo(Handle* self, int) { CHECK(self == &g_parent.Chicken); Say("let go"); self->Object = 0; }
extern "C" void __fastcall Push(Things* self, int, const Thing* value) { int i, m = self->last - self->first; Thing* p = (Thing*)malloc((m + 1) * sizeof(Thing)); for (i = 0; i < m; ++i) p[i] = self->first[i]; p[m] = *value; if (value->Count) ++value->Count->Refs; free(self->first); self->first = p; self->last = self->end = p + m + 1; }
extern "C" const float Zero = 0.0001f;
#pragma comment(linker, "/alternatename:?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z=@Things2@8")
#pragma comment(linker, "/alternatename:?GetDistanceBetweenThingAndPosition@@YIMABVCScriptThing@@ABVC3DVector@@@Z=@ThingAway@8")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Unit@8")
#pragma comment(linker, "/alternatename:?Rotate@C3DVector@@QAEXABV1@M@Z=@Turn@16")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@HandleValid@8")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@HandleLetGo@8")
#pragma comment(linker, "/alternatename:?push_back@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXABVCScriptThing@@@Z=@Push@12")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Zero")
extern "C" void __fastcall Row(Chicken* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?Main@CKickedChicken@CV_ChickenKickingScript@NScript@@EAEXXZ")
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
static int g_named = 0; static const float g_none[3] = { -1, -2, -3 };
static long Reply(const char* name)
{
    if (IS("GetThingWithScriptName")) return g_named++; if (IS("GetHero")) return Any(6) ? 20 + Any(3) : -1; if (IS("MsgIsKicked")) return Any(3) == 0; if (IS("GetPos")) return (long)(g_me < 0 ? g_none : g_bodies[g_me].Pos); if (IS("StartScriptingEntity")) return Any(3) == 0;
    if (IS("EntityGetShotStrikePos")) { if (Any(4)) return 0; g_vector[0] = (float)(Any(41) - 20); g_vector[1] = (float)(Any(41) - 20); g_vector[2] = (float)Any(5); return 1; } return 0;
}
static const float* Pos(int id) { return GetPos(id); }
static int Named(const char* name) { return GetThingWithScriptName(name); }
static bool g_edge = false;                                                            // on the very edge of a sector: the rounding decides, nothing is asked of it
static double Angle(const double* v) { return std::atan2(v[1], v[0]); }
static bool Fair(int arena, float d1, float d2, float d3, float d4)
{
    static const char* const names[4] = { "FirstAngleMarker", "SecondAngleMarker", "ThirdAngleMarker", "FourthAngleMarker" }; int i, k, marks[4]; const double pi = 3.14159265358979; double to[3], a[3], b[3]; const float* p = Pos(arena); to[0] = g_strike[0] - p[0]; to[1] = g_strike[1] - p[1]; for (i = 0; i < 4; ++i) marks[i] = Named(names[i]); g_sector = 0;
    for (i = 1; i < 4; ++i) {
        const float* q = Pos(arena); p = Pos(marks[i - 1]); for (k = 0; k < 2; ++k) a[k] = p[k] - q[k]; q = Pos(arena); p = Pos(marks[i]); for (k = 0; k < 2; ++k) b[k] = p[k] - q[k]; if ((a[0] == 0 && a[1] == 0) || (b[0] == 0 && b[1] == 0)) continue;
        double open = Angle(b) - Angle(a); while (open > pi) open -= 2 * pi; while (open < -pi) open += 2 * pi; if (open < 0) open = -open; double middle = Angle(a) + open / 2, off = Angle(to) - middle; if (to[0] == 0 && to[1] == 0) { if (0 > std::cos(open / 2)) g_sector = i; continue; } while (off > pi) off -= 2 * pi; while (off < -pi) off += 2 * pi; if (off < 0) off = -off; if (off < open / 2) g_sector = i; if (off < open / 2 + 1e-4 && off > open / 2 - 1e-4) g_edge = true;       // half the opening to both sides of the middle, turned on from the first marker
    }
    Pos(arena); float d = Away(arena, g_strike); long band = d > d4 ? 4 : d > d3 ? 3 : d > d2 ? 2 : d > d1 ? 1 : 0; if (End()) return false; g_band = band; return true;
}
static void Told()
{
    static const char* const lines[8] = { "FirstLineMarker", "SecondLineMarker", "ThirdLineMarker", "FourthLineMarker", "RearRight", "MidRight", "MidRight2", "FrontRight" }; float d[8]; int i; g_named = 0; g_landed = g_edge = false; g_told_had = g_had; g_sector = g_band = 0x5A5A5A5A; int arena = Named("ChickenKickingArena"); for (i = 0; i < 8; ++i) d[i] = Between(arena, Named(lines[i]));
    const float *a = Pos(Named("FoulLineMarkerA")), *b = Pos(Named("FoulLineMarkerB")); g_band = 0;
    for (;;) {
        NewScriptFrame(); if (End()) return; if (MsgIsKicked(3)) { if (End()) return; char t[8]; std::sprintf(t, "%d", rand() % 4 + 1); PlaySoundOnThing(3, Join("SND_MM_CHICKEN_BUKARK_0", t)); } const float* h = Pos(GetHero());
        if (EntityGetShotStrikePos(3, g_strike)) { if (End()) return; break; } if ((a[0] - h[0]) * (b[1] - h[1]) - (a[1] - h[1]) * (b[0] - h[0]) > 0) { if (End()) return; g_band = -1; break; }
    }
    if (End()) return; if (g_band == 0) { if (End()) return; if (!Fair(arena, d[0], d[1], d[2], d[3])) return; } g_landed = true; if (g_had) Say("let go"); g_told_had = false; while (!StartScriptingEntity(3, 0, 4)) { NewScriptFrame(); if (End()) return; } End();
}
static void Real() { std::memset(&g_parent, 0x5A, sizeof(g_parent)); g_parent.Landed = false; g_parent.Chicken.Object = g_had ? &g_parent : 0; g_chicken.TheGame = &g_game; Make(&g_chicken.Me, 3); g_chicken.Class = &g_parent; g_named = 0; Row(&g_chicken, 0); Drop(&g_chicken.Me); }
int main()
{
    int end_at, i, sectors[4] = { 0, 0, 0, 0 }; unsigned long seed; Tables(); for (seed = 1; seed <= 700; ++seed) for (end_at = seed % 7 ? 60 : 1; end_at <= 60 && g_bad == 0; end_at += 1 + end_at / 12) {
        g_random = seed * 77; for (i = 0; i < BODIES; ++i) { g_bodies[i].Pos[0] = (float)(Any(41) - 20); g_bodies[i].Pos[1] = (float)(Any(41) - 20); g_bodies[i].Pos[2] = (float)Any(5); } if (seed % 3) for (i = 20; i < 23; ++i) { g_bodies[i].Pos[0] = g_bodies[9].Pos[0]; g_bodies[i].Pos[1] = g_bodies[9].Pos[1]; } g_had = seed % 2 != 0;
        Begin(false, end_at, seed); Real(); Same(); Begin(true, end_at, seed); Told(); Compare(); CHECK(g_parent.Landed == g_landed && g_parent.Band == g_band && (g_edge || g_parent.Sector == g_sector) && (g_parent.Chicken.Object != 0) == g_told_had && g_parent.After == 0x5A5A5A5A); if (g_sector >= 0 && g_sector < 4) ++sectors[g_sector];
    }
    CHECK(sectors[0] > 20 && sectors[1] > 5 && sectors[2] > 5 && sectors[3] > 5); if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00e64210_TEST PASS\n");
    return 0;
}
