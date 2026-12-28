// Behaviour test of 0x00D732F0 CQ_HangingTreeGoodScript::RemoveParty, linked with the row's own object: the collected guards, the exit camera, the removals and the end of
// every thing and handle, in order.
// Every outside function and every virtual slot the row uses is a stand-in that notes what it was given; everything else ends the test.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Row@12=?RemoveParty@CQ_HangingTreeGoodScript@NScript@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@8")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseEnd@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@ThingBaseEnd@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEPAVCScriptThing@@PAV3@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Thing { void** Table; struct Body* Data; Block* Info; };                                  // engine/CScriptThing.h, 12 bytes; Data: a stand-in body
struct Body { const char* Name; bool Alive; };
struct Handle { void* Table; void* Pointer; const char* Data; Block* Info; };                    // the scripted and the movie handle, 16 bytes
struct Text { const char* Chars; };
static char g_log[4096];
static void Log(const char* format, const char* a = "", const char* b = "", const char* c = "") { char t[256]; std::sprintf(t, format, a, b, c); if (std::strlen(g_log) + std::strlen(t) < sizeof g_log) std::strcat(g_log, t); }
static const char* Bool(int b) { return (b & 0xFF) ? "1" : "0"; }
static Block* g_freed[16]; static int g_frees;
void operator delete(void* p) { for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) Unexpected(); if (g_frees < 16) g_freed[g_frees++] = static_cast<Block*>(p); else Unexpected(); }
static void __fastcall Die(void* data) { Log("die %s;", static_cast<const char*>(data)); }
static Block* Hold(Block* b, const char* name) { b->Count = 1; b->Delete = &Die; b->Data = const_cast<char*>(name); return b; }
static void* g_thingTable[79];
static int g_texts;
extern "C" Text* __fastcall TextMake(Text* t, int, const char* s, long n) { if (n != -1) Unexpected(); t->Chars = s; ++g_texts; return t; }
extern "C" void __fastcall TextEnd(Text* t, int) { if (!t->Chars) Unexpected(); t->Chars = 0; --g_texts; }
static Handle* g_handle[4]; static int g_handles, g_alive;                                       // handles are numbered in the order they are made
static const char* Number(const void* h) { static const char* n[4] = { "1", "2", "3", "4" }; for (int i = 0; i < g_handles; ++i) if (g_handle[i] == h) return n[i]; return "?"; }
extern "C" void* __fastcall BaseMake(Handle* h, int) { static Block wrong; if (g_handles == 4) Unexpected(); g_handle[g_handles++] = h; ++g_alive; h->Pointer = 0; h->Data = "not set"; h->Info = &wrong; Log("+%s;", Number(h)); return h; }
extern "C" void __fastcall BaseEnd(Handle* h, int) { --g_alive; Log("-%s;", Number(h)); }
static void Fill(Handle* h, Block* b, const char* name) { if (h->Data || h->Info) Unexpected(); h->Info = Hold(b, name); h->Data = name; }
static void* g_gameTable[480]; static void** g_game = g_gameTable; static Block g_movieBlock;
static void Game(const void* g) { if (g != &g_game) Unexpected(); }
static void __fastcall Trap(void*) { Unexpected(); }
static void __fastcall Movie(void* g, int, const Text* t, Handle* h) { Game(g); Log("movie '%s' %s;", t->Chars, Number(h)); Fill(h, &g_movieBlock, "movie handle"); }
static void __fastcall PauseAll(void* g, int, int b) { Game(g); Log("pause %s;", Bool(b)); }
static void __fastcall Remove(void* g, int, const Thing* t, int a, int b) { Game(g); Log("remove %s %s%s;", t->Data->Name, Bool(a), Bool(b)); }
static int g_checks, g_termAt;
#define CHECK(x) if (!(x)) { std::printf("00d732f0_TEST FAIL line %d [%s]\n", __LINE__, g_log); return 1; }
static union { unsigned char Raw[0xC0]; void* Align; } g_self;                                   // CQ_HangingTreeGoodScript
#define SETUP g_self.Raw[0x49]
#define START g_self.Raw[0x59]
#define PRISONER (*reinterpret_cast<Thing*>(g_self.Raw + 0x74))
struct Things { Thing* First; Thing* Last; Thing* End; };
#define GUARDS (*reinterpret_cast<Things*>(g_self.Raw + 0xAC))
static Thing g_guards[4]; static Body g_guard[3] = { { "G0", true }, { "G1", false }, { "G2", true } }, g_stale = { "stale", true };
static Body g_cam = { "Cam", true }, g_old = { "old prisoner", true }, g_prisoner = { "Prisoner", true };
static Block g_camBlock, g_oldBlock, g_prisonerBlock; static int g_things, g_count;
static bool __fastcall IsAlive(const Thing* t) { Log("alive %s;", t->Data->Name); return t->Data->Alive; }
static void __fastcall EndGuard(Thing* t, int, int flags) { if (flags || t != GUARDS.Last) Unexpected(); Log("~%s;", t->Data->Name); t->Data = 0; }
extern "C" void __fastcall ThingBaseEnd(Thing* t, int) { if (t->Data || t->Info || t->Table == g_thingTable) Unexpected(); --g_things; }     // the row has let the block go and put its own table back
extern "C" bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); return ++g_checks >= g_termAt; }
extern "C" Thing* __fastcall Erase(Things* v, int, Thing* first, Thing* last) { if (v != &GUARDS || first != v->First || last != v->Last) Unexpected(); Log("clear;"); v->Last = first; return first; }
static long __fastcall All(void* g, int, const Text* name, Things* to)
{
    Game(g); if (to != &GUARDS || to->Last != to->First) Unexpected(); Log("all %s;", name->Chars);
    for (int i = 0; i < g_count; ++i) { to->Last->Table = g_thingTable; to->Last->Data = &g_guard[i]; ++to->Last; } return g_count;
}
static Thing* __fastcall ByName(void* g, int, Thing* to, const Text* name)
{
    Game(g); Log("thing %s;", name->Chars); to->Table = g_thingTable; ++g_things;
    if (!std::strcmp(name->Chars, "HTG_ExitCam")) { to->Data = &g_cam; to->Info = Hold(&g_camBlock, "Cam"); } else { to->Data = &g_prisoner; to->Info = Hold(&g_prisonerBlock, "Prisoner"); } return to;
}
static void __fastcall Camera(void* g, int, const Thing* t, const void* pos, const void* set, float time, long a, long b) { Game(g); if (pos || set || time != -1.0f || a != 0 || b != -1) Unexpected(); Log("camera %s start %s;", t->Data->Name, Bool(START)); }
static void __fastcall Pause(void* g, int, float s) { Game(g); char t[16]; std::sprintf(t, "%g", s); Log("wait %s start %s;", t, Bool(START)); }
static bool __fastcall FadeOut(void* g, int, float a, float b, unsigned long colour) { Game(g); if (a != 1.0f || b != 1.0f || colour != 0xFF000000) Unexpected(); Log("fade out;"); return true; }
static void __fastcall FadeIn(void* g) { Game(g); Log("fade in;"); }
static void __fastcall Default(void* g) { Game(g); Log("default start %s;", Bool(START)); }
extern "C" void __fastcall Row(void*, int, int);
static void Go(int camera, int termAt, int guards, bool prisoner)
{
    g_log[0] = 0; g_frees = g_texts = g_handles = g_alive = g_checks = g_things = 0; g_termAt = termAt; g_count = guards; g_prisoner.Alive = prisoner;
    std::memset(g_self.Raw, 0xAA, sizeof g_self.Raw); *reinterpret_cast<void***>(g_self.Raw + 0x40) = reinterpret_cast<void**>(&g_game); START = 0; SETUP = 1;
    PRISONER.Table = g_thingTable; PRISONER.Data = &g_old; PRISONER.Info = Hold(&g_oldBlock, "old prisoner");
    GUARDS.First = g_guards; GUARDS.Last = g_guards + 1; GUARDS.End = g_guards + 4; g_guards[0].Table = g_thingTable; g_guards[0].Data = &g_stale;
    Row(g_self.Raw, 0, 0x5500 | camera);
}
static bool Even() { return !g_texts && !g_alive && !g_things && GUARDS.First == g_guards && GUARDS.End == g_guards + 4; }
static bool Freed(Block* a, Block* b = 0, Block* c = 0) { return g_frees == 1 + (b != 0) + (c != 0) && g_freed[0] == a && (!b || g_freed[1] == b) && (!c || g_freed[2] == c); }
static bool Taken() { return PRISONER.Table == g_thingTable && PRISONER.Data == &g_prisoner && PRISONER.Info == &g_prisonerBlock && g_prisonerBlock.Count == 1 && GUARDS.Last == g_guards && !START; }
int main()
{
    int i; for (i = 0; i < 480; ++i) g_gameTable[i] = &Trap; for (i = 0; i < 79; ++i) g_thingTable[i] = &Trap;
    g_thingTable[0] = &EndGuard; g_thingTable[75] = &IsAlive;
    g_gameTable[72] = &ByName; g_gameTable[75] = &All; g_gameTable[108] = &Remove; g_gameTable[370] = &Movie; g_gameTable[373] = &FadeOut; g_gameTable[374] = &FadeIn; g_gameTable[376] = &Pause; g_gameTable[379] = &PauseAll;
    g_gameTable[411] = &Camera; g_gameTable[416] = &Default;
#define BEGIN "clear;all HTG_Guard;thing HTG_ExitCam;"
#define SCENE "+1;movie '' 1;pause 1;camera Cam start 0;wait 3 start 1;fade out;wait 1 start 1;pause 0;die movie handle;-1;"
#define PARTY "alive G2;remove G2 01;~G2;alive G1;~G1;alive G0;remove G0 01;~G0;"
#define LAST "thing HTG_Prisoner;die old prisoner;alive Prisoner;"
    Go(0, 99, 3, true); CHECK(!std::strcmp(g_log, BEGIN PARTY LAST "remove Prisoner 01;die Cam;") && Even() && Taken() && !SETUP && !g_checks && Freed(&g_oldBlock, &g_camBlock));   // without the camera the thread is not asked
    Go(1, 99, 3, true); CHECK(!std::strcmp(g_log, BEGIN SCENE PARTY LAST "remove Prisoner 01;default start 0;fade in;die Cam;") && Even() && Taken() && !SETUP && Freed(&g_movieBlock, &g_oldBlock, &g_camBlock));
    Go(1, 99, 0, false); CHECK(!std::strcmp(g_log, BEGIN SCENE LAST "default start 0;fade in;die Cam;") && Even() && Taken() && !SETUP);             // no guards, a dead prisoner: nothing is removed
    Go(1, 1, 3, true); CHECK(!std::strcmp(g_log, BEGIN "die Cam;") && Even() && Freed(&g_camBlock) && SETUP && GUARDS.Last == g_guards + 3 && PRISONER.Data == &g_old && g_oldBlock.Count == 1);   // ended before the camera
    Go(1, 2, 1, false); CHECK(!std::strcmp(g_log, BEGIN SCENE "alive G0;remove G0 01;~G0;" LAST "die Cam;") && Even() && Taken() && SETUP);        // ended before the camera is given back: still set up
    std::printf("00d732f0_TEST PASS\n");
    return 0;
}
