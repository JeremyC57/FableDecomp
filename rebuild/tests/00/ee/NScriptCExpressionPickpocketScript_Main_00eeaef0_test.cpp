// Behaviour test for 0x00EEAEF0 NScript::CExpression_PickpocketScript::Main (links the REAL row object: the row body, its expanded
// CIsThingConscious ctor / dtor, the expanded movie ctor, the expanded CScriptThing assignment and loop-temporary destructor, the row
// TU's out-of-line ~CScriptThing / IsAlive / GetPThing / movie-dtor COMDATs -- run as compiled). No class models: every external the
// row names is bound with /alternatename to an extern "C" __fastcall stub (thiscall-compatible, unused edx) or to a trap; every virtual
// goes through a hand-built vtable (Game slots 7, 70, 71, 168, 169, 228, 241, 281, 290, 342, 343, 344, 347, 370, 379, 395, 475, 512, 654,
// 655; the hero's slot 21 MsgIsHitBy; the target implementation's slots 11 GetPThing and 75 IsAlive). The script object is raw storage
// with Game at +0x40; pGlobalScriptDef points at a buffer with the three pickpocket fields at +0x1010 / +0x1014 / +0x1018.
// Counted pointers: CCPPointerInfo {RefCount, DeleteFunc, Data}; targets are persistent (the game keeps a reference) or fresh (the
// returned temporary holds the only one), so the expanded release (DeleteFunc + operator delete) runs in the loop and at the exits.
// Reference model: Model() below, written from the script's statements (float steps in double with the row's float stores); every run is
// compared event by event plus the bar values and the final reference counts of every thing, string and movie.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern "C" __declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(void*);
extern "C" __declspec(dllimport) void __stdcall ExitProcess(unsigned int);
static long __stdcall Crash(void*) { printf("FAIL crash\n"); ExitProcess(3); return 0; }
extern "C" void __cdecl VirtualTrap() { printf("FAIL unexpected virtual / trap call\n"); ExitProcess(3); }
#pragma comment(linker, "/alternatename:??_GCIsThingConscious@NScript@@UAEPAXI@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?Clone@CIsThingConscious@NScript@@UBEPAVCPredicateBase@2@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_VirtualTrap")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@MovieDtor@8")
#pragma comment(linker, "/alternatename:??RCIsThingConscious@NScript@@UBE_NXZ=@FilterCallOp@8")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseClassDtor@8")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseObjectCtor@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StrCtor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrDtor@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@IsTerm@8")
#pragma comment(linker, "/alternatename:?SetPredicate@CScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_gScriptDefPtr")
#pragma comment(linker, "/alternatename:_ScriptThingVtbl=??_7CScriptThing@@6B@")
extern "C" void __fastcall CallMain(void* self);   // the row (virtual, thiscall: this in ecx)
#pragma comment(linker, "/alternatename:@CallMain@4=?Main@CExpression_PickpocketScript@NScript@@UAEXXZ")
extern "C" const void* ScriptThingVtbl[];

static int failures;
static void check(bool ok, const char* what, int k) { if (!ok) { ++failures; if (failures < 40) printf("FAIL %s (case %d)\n", what, k); } }

// ---- scripted inputs ------------------------------------------------------------------------------------------------------------
struct Script { const char* s; int pos; char dflt; };
static char NextC(Script& sc) { char c = sc.s[sc.pos]; if (!c) return sc.dflt; ++sc.pos; return c; }
static bool Next(Script& sc) { return NextC(sc) == '1'; }
static Script sTerm, sHeld, sHit, sAlive, sTarget;   // past the end: terminating / held / not hit / alive / persistent target A
static bool pickable, inMovie;
static long statLevel, statMax, fps; enum { NRV = 64 }; static const int* randVals; static int randPos;

// ---- event log ------------------------------------------------------------------------------------------------------------------
enum { MAXEV = 60000 };
static char got[MAXEV + 1]; static int ngot;
static void Ev(char c) { if (ngot < MAXEV) got[ngot++] = c; }
static int curCase;
static void Bad(const char* what) { check(false, what, curCase); }

// ---- fixtures -------------------------------------------------------------------------------------------------------------------
static union { unsigned char b[0x60]; double a; } self;                // CExpression_PickpocketScript (0x44)
static union { unsigned char b[0x1020]; double a; } def;                // CScriptDef: +0x1010 / +0x1014 floats, +0x1018 long
extern "C" { void* gScriptDefPtr = def.b; }
static void* gameVtbl[800]; static void* gameObj[1];
static void* heroVtbl[80]; static void* heroImplVtbl[80]; static void* heroImpl[1];
struct Info { long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
static Info heroInfo; static void* hero[3];                             // CScriptThing {vptr, Data, Info}
static void* implVtbl[80]; static void* targetVtbl[1];
enum { MAXFRESH = 4096 };
static void* implObj[2 + MAXFRESH][1];                                  // 0 = target A, 1 = target B, 2.. = fresh targets
static Info infos[2 + MAXFRESH]; static int nfresh; static int deleted[2 + MAXFRESH], released[2 + MAXFRESH];
static float bar[MAXEV]; static int nbar;
static int InfoIndex(const void* p) { for (int i = 0; i < 2 + nfresh; ++i) if (p == &infos[i]) return i; return -1; }

static int liveStrings;
static const char* questText = "Q_EXPRESSION_PICKPOCKET_INSTANCE";
extern "C" void* __fastcall StrCtor(const char** s, void*, const char* text, long len) { *s = text; ++liveStrings; if (len != -1) Bad("string length"); return s; }
extern "C" void __fastcall StrDtor(const char** s, void*) { --liveStrings; *s = 0; }

static void __fastcall DeleteFunc(void* data)
{
    int i = -1; for (int k = 0; k < 2 + nfresh; ++k) if (implObj[k] == data) i = k;
    if (i < 2) { Bad("DeleteFunc on a fresh target's data"); return; }
    if (infos[i].RefCount != 0) Bad("DeleteFunc at reference count 0");
    ++released[i]; Ev('R');
}
static int lastFreed;
void __cdecl operator delete(void* p)
{
    int i = InfoIndex(p);
    if (i < 2 || released[i] != 1 || deleted[i]) { Bad("operator delete of a released fresh CCPPointerInfo"); return; }
    ++deleted[i];
}
static void** targetAddr; static void** tempAddr; static void* filterAddr;
extern "C" void* __fastcall ThingCopy(void** t, void*, void* const* o)
{ t[0] = o[0]; t[1] = o[1]; t[2] = o[2]; if (t[2]) ++((Info*)t[2])->RefCount; Ev('C'); return t; }
extern "C" void __fastcall BaseClassDtor(void** t, void*)
{
    if (t[0] != (void*)ScriptThingVtbl) Bad("~CScriptThing sets the CScriptThing vtable before ~CBaseClass");
    if (t[1] != 0 || t[2] != 0) Bad("~CCountedPointer zeroes Data and Info");
    if (t == (void**)((char*)filterAddr + 4)) Ev('D'); else if (t == targetAddr) Ev('d'); else if (t == tempAddr) Ev('~'); else Bad("~CBaseClass receiver");
}
extern "C" bool __fastcall FilterCallOp(void*, void*) { VirtualTrap(); return false; }
extern "C" void __fastcall SetPredicate(void* s, void*, void** filter)
{
    if (s != self.b) Bad("SetPredicate receiver");
    void** vt = (void**)filter[0];
    if (!vt || vt[0] != (void*)FilterCallOp) Bad("filter vtable slot 0 = CIsThingConscious::operator()");
    if (filter[1] != heroVtbl || filter[2] != heroImpl || filter[3] != &heroInfo) Bad("filter Thing is a copy of the hero");
    if (heroInfo.RefCount != 101) Bad("hero copy shares the hero's count");
    filterAddr = filter; Ev('S');
}
extern "C" bool __fastcall IsTerm(void* s, void*) { if (s != self.b) Bad("terminate receiver"); bool t = Next(sTerm); Ev(t ? 'T' : 't'); return t; }
static void* movieAddr; static int liveMovies;
extern "C" void* __fastcall BaseObjectCtor(void* m, void*) { movieAddr = m; ++liveMovies; Ev('B'); return m; }
extern "C" void __fastcall MovieDtor(void** m, void*)
{
    if (m != movieAddr) Bad("movie dtor receiver");
    if (m[2] != 0 || m[3] != 0) Bad("movie PImp released and zeroed by the dtor");
    --liveMovies; Ev('b');
}
extern "C" int __cdecl rand(void) { Ev('?'); return randVals[randPos++ % NRV]; }

// hero slot 21; target implementation slots 11 and 75
static bool __fastcall H_MsgIsHitBy(void* t, void*, const char* const* n) { if (t != hero) Bad("MsgIsHitBy on the hero"); if (strcmp(*n, "")) Bad("MsgIsHitBy name"); bool h = Next(sHit); Ev(h ? 'H' : 'h'); return h; }
static bool __fastcall I_IsAlive(void* t, void*) { if (!targetAddr || t != targetAddr[1]) Bad("IsAlive on the targeted thing's data"); bool a = Next(sAlive); Ev(a ? 'A' : 'a'); return a; }
static void* __fastcall I_GetPThing(void* t, void*) { if (!targetAddr || t != targetAddr[1]) Bad("GetPThing on the targeted thing's data"); Ev('g'); return (char*)t + 1; }

// game interface
static void CheckGame(void* t) { if (t != gameObj) Bad("Game receiver"); }
static void CheckTarget(const void* p) { if (p != targetAddr) Bad("the targeted thing"); }
static void __fastcall G_NewScriptFrame(void* t, void*) { CheckGame(t); Ev('N'); }
static void* __fastcall G_GetHero(void* t, void*) { CheckGame(t); return hero; }
static void* __fastcall G_GetHeroTargetedThing(void* t, void*, void** ret)
{
    CheckGame(t);
    char c = NextC(sTarget); int i = -1;
    if (c == '1') i = 0; else if (c == '2') i = 1;
    else if (c == '3') { if (nfresh >= MAXFRESH) { Bad("too many fresh targets"); i = 0; } else { i = 2 + nfresh++; infos[i].RefCount = 0; infos[i].DeleteFunc = DeleteFunc; infos[i].Data = implObj[i]; implObj[i][0] = implVtbl; } }
    ret[0] = targetVtbl;
    if (i < 0) { ret[1] = 0; ret[2] = 0; } else { ret[1] = implObj[i]; ret[2] = &infos[i]; ++infos[i].RefCount; }
    if (!targetAddr) targetAddr = ret; else { if (ret == targetAddr) Bad("loop target is a temporary"); tempAddr = ret; }
    Ev('G'); return ret;
}
static long __fastcall G_GetHeroStatLevel(void* t, void*, int s) { CheckGame(t); if (s != 5) Bad("stat = HERO_STAT_SKILL_STEALTH"); Ev('l'); return statLevel; }
static long __fastcall G_GetHeroStatMax(void* t, void*, int s) { CheckGame(t); if (s != 5) Bad("stat max = HERO_STAT_SKILL_STEALTH"); Ev('x'); return statMax; }
static bool __fastcall G_IsDPadHeld(void* t, void*, const char* const* n) { CheckGame(t); if (strcmp(*n, "EXPRESSION_PICKPOCKET")) Bad("expression name"); bool h = Next(sHeld); Ev(h ? 'E' : 'e'); return h; }
static void __fastcall G_SendEntityEvent(void* t, void*, int e, const void* from, const void* to, void* pthing)
{ CheckGame(t); if (e != 19 || from != hero) Bad("SendEntityEvent(EVENT_HERO_HAS_BEEN_SPOTTED_PICKPOCKETING, hero, ..)"); CheckTarget(to); if (pthing != (char*)targetAddr[1] + 1) Bad("event thing = GetPThing()"); Ev('O'); }
static void __fastcall G_DeactivateQuestLater(void* t, void*, const char* const* n, unsigned long d) { CheckGame(t); if (*n != questText || d != 0) Bad("DeactivateQuestLater(active quest, 0)"); Ev('Q'); }
static void __fastcall G_SetQuestAsPersistent(void* t, void*, const char* const* n, bool p) { CheckGame(t); if (*n != questText || p) Bad("SetQuestAsPersistent(active quest, false)"); Ev('P'); }
static void __fastcall G_DisplayMiniGameInfo(void* t, void*, bool on, int type) { CheckGame(t); if (type != 3) Bad("MINIGAME_PICKPOCKET"); Ev(on ? 'I' : 'i'); }
static void __fastcall G_UpdateBar(void* t, void*, float v) { CheckGame(t); if (nbar < MAXEV) bar[nbar++] = v; Ev('U'); }
static bool __fastcall G_IsEntityPickPocketable(void* t, void*, const void* th) { CheckGame(t); CheckTarget(th); Ev('p'); return pickable; }
static void __fastcall G_EntitySetAsPickPocketed(void* t, void*, const void* th) { CheckGame(t); CheckTarget(th); Ev('X'); }
static void __fastcall G_StartMovieSequence(void* t, void*, const char* const* n, void* m) { CheckGame(t); if (strcmp(*n, "") || m != movieAddr) Bad("StartMovieSequence(\"\", the movie)"); Ev('V'); }
static void __fastcall G_PauseAll(void* t, void*, bool on) { CheckGame(t); Ev(on ? 'Z' : 'z'); }
static bool __fastcall G_IsInMovieSequence(void* t, void*) { CheckGame(t); Ev('m'); return inMovie; }
static void __fastcall G_Facing(void* t, void*, const void* th, const void* to, bool b) { CheckGame(t); CheckTarget(th); if (to != hero || !b) Bad("EntitySetFacingAngleTowardsThing(target, hero, true)"); Ev('Y'); }
static void __fastcall G_SetCutscene(void* t, void*, const void* th, int b) { CheckGame(t); CheckTarget(th); if (b != 0 && b != 1) Bad("cutscene behaviour"); Ev(b ? 'K' : 'J'); }
static long __fastcall G_GetConstantFPS(void* t, void*) { CheckGame(t); Ev('F'); return fps; }
static void* __fastcall G_GetActiveQuestName(void* t, void*, const char** ret) { CheckGame(t); *ret = questText; ++liveStrings; return ret; }

// ---- reference model ------------------------------------------------------------------------------------------------------------
static char want[MAXEV + 1]; static int nwant; static float wbar[MAXEV]; static int nwbar;
static void W(char c) { if (nwant < MAXEV) want[nwant++] = c; }
static Script mTerm, mHeld, mHit, mAlive, mTarget; static int mRand, mNfresh, mCur; static long mcnt[2 + MAXFRESH];
static float durF, spotF; static long chance;
static bool MT() { bool t = Next(mTerm); W(t ? 'T' : 't'); return t; }
static int MG()
{
    char c = NextC(mTarget); int i = -1;
    if (c == '1') i = 0; else if (c == '2') i = 1; else if (c == '3' && mNfresh < MAXFRESH) { i = 2 + mNfresh++; mcnt[i] = 0; } else if (c == '3') i = 0;
    if (i >= 0) ++mcnt[i];
    W('G'); return i;
}
static void MRelease(int i) { if (i >= 0 && --mcnt[i] == 0) W('R'); }
static bool MAlive() { if (mCur < 0) return false; bool a = Next(mAlive); W(a ? 'A' : 'a'); return a; }
static void MTargetDtor() { MRelease(mCur); W('d'); }
static void MExit() { W('z'); W('b'); MTargetDtor(); }
static void Model()
{
    W('C'); W('S'); W('D'); W('N');
    if (MT()) return;
    W('P'); mCur = MG(); W('p');
    if (!pickable) { if (MT()) { MTargetDtor(); return; } W('Q'); MTargetDtor(); return; }
    W('m');
    if (inMovie) { if (MT()) { MTargetDtor(); return; } W('Q'); MTargetDtor(); return; }
    W('B'); W('V'); W('Z'); W('I'); W('K'); W('Z');
    long spotted = 0; bool fin = false, term = false, been = false; float pct = 0.0f;
    float td = durF;
    W('l'); float lv1 = (float)((double)statLevel + 1.0);
    W('x'); double ratio = (double)lv1 / ((double)statMax + 1.0);
    td = (float)((double)td / ratio);
    W('F'); double prod = (double)fps * (double)td; td = (float)prod; long timer = (long)prod;
    long last = timer;
    while (!fin) {
        W('N'); if (MT()) { MExit(); return; }
        bool held = Next(mHeld); W(held ? 'E' : 'e');
        if (!held) {
            if (MT()) { MExit(); return; }
            if (been) { if (MT()) { MExit(); return; } if (spotted > 0) { if (MT()) { MExit(); return; } been = false; } }
            fin = true;
        }
        bool hit = Next(mHit); W(hit ? 'H' : 'h');
        if (hit) { if (MT()) { MExit(); return; } fin = term = true; }
        if (been) { if (MT()) { MExit(); return; } if (spotted == 0) { if (MT()) { MExit(); return; } fin = true; } }
        double p = 1.0 - (double)timer / (double)td; pct = (float)p;
        if (p > 1.0) { if (MT()) { MExit(); return; } pct = 1.0f; }
        W('U'); if (nwbar < MAXEV) wbar[nwbar++] = pct;
        int n = MG();
        if (n != mCur) { MRelease(mCur); mCur = n; if (n >= 0) ++mcnt[n]; }
        MRelease(n); W('~');
        if (MAlive()) {
            if (MT()) { MExit(); return; }
            if (pct >= 1.0f) { if (MT()) { MExit(); return; } fin = true; }
            else {
                if (MT()) { MExit(); return; }
                long sec = timer;
                if (sec < last) {
                    if (MT()) { MExit(); return; }
                    W('?'); long r = randVals[mRand++ % NRV] % 100;
                    if (r < chance) {
                        if (MT()) { MExit(); return; }
                        been = true; W('F'); spotted = (long)((double)fps * (double)spotF); W('Y');
                    }
                    last = sec;
                }
            }
        } else {
            if (MT()) { MExit(); return; }
            fin = true;
        }
        if (timer > 0) { if (MT()) { MExit(); return; } --timer; }
        if (spotted > 0) { if (MT()) { MExit(); return; } --spotted; }
    }
    if (MT()) { MExit(); return; }
    W('z'); W('J'); W('i');
    if (!term) {
        if (MT()) { MExit(); return; }
        if (MAlive()) {
            if (MT()) { MExit(); return; }
            W('J');
            if (been) { if (MT()) { MExit(); return; } W('g'); W('O'); }
            else {
                if (MT()) { MExit(); return; }
                W('?'); long r = randVals[mRand++ % NRV] % 100;
                if ((double)r < (double)pct * 100.0) { if (MT()) { MExit(); return; } W('X'); }
            }
        }
    }
    W('z'); W('b'); W('Q'); MTargetDtor();
}

static void Run(const char* tm, const char* held, const char* hit, const char* alive, const char* tgt, bool pk, bool mv,
                float dur, float spot, long ch, long lvl, long mx, long f, const int* rv, int k)
{
    curCase = k;
    sTerm.s = mTerm.s = tm; sHeld.s = mHeld.s = held; sHit.s = mHit.s = hit; sAlive.s = mAlive.s = alive; sTarget.s = mTarget.s = tgt;
    sTerm.pos = sHeld.pos = sHit.pos = sAlive.pos = sTarget.pos = mTerm.pos = mHeld.pos = mHit.pos = mAlive.pos = mTarget.pos = 0;
    sTerm.dflt = mTerm.dflt = '1'; sHeld.dflt = mHeld.dflt = '1'; sHit.dflt = mHit.dflt = '0'; sAlive.dflt = mAlive.dflt = '1';
    sTarget.dflt = mTarget.dflt = '1';
    pickable = pk; inMovie = mv; durF = dur; spotF = spot; chance = ch; statLevel = lvl; statMax = mx; fps = f;
    memcpy(def.b + 0x1010, &dur, 4); memcpy(def.b + 0x1014, &spot, 4); memcpy(def.b + 0x1018, &ch, 4);
    randVals = rv; randPos = mRand = 0;
    mNfresh = 0; mcnt[0] = mcnt[1] = 1;
    ngot = nwant = nbar = nwbar = 0; Model();
    liveStrings = liveMovies = 0; movieAddr = 0; targetAddr = tempAddr = 0; filterAddr = 0; nfresh = 0;
    heroInfo.RefCount = 100; infos[0].RefCount = infos[1].RefCount = 1;
    memset(released, 0, sizeof released); memset(deleted, 0, sizeof deleted);
    memset(self.b, 0x5A, sizeof self.b); void* g = gameObj; memcpy(self.b + 0x40, &g, 4);
    CallMain(self.b);
    got[ngot] = 0; want[nwant] = 0;
    if (strcmp(got, want)) { ++failures; if (failures < 40) printf("FAIL case %d events\n  got  %s\n  want %s\n", k, got, want); return; }
    check(nbar == nwbar, "bar update count", k);
    for (int i = 0; i < nbar && i < nwbar; ++i) if (memcmp(&bar[i], &wbar[i], 4)) { check(false, "bar value", k); printf("   bar %d: %.9g want %.9g\n", i, bar[i], wbar[i]); break; }
    check(liveStrings == 0, "every CCharString destroyed", k);
    check(liveMovies == 0, "movie destroyed", k);
    check(heroInfo.RefCount == 100, "hero reference count restored", k);
    check(infos[0].RefCount == 1 && infos[1].RefCount == 1, "persistent target counts restored", k);
    check(nfresh == mNfresh, "fresh target count", k);
    for (int i = 2; i < 2 + nfresh; ++i) check(infos[i].RefCount == 0 && released[i] == 1 && deleted[i] == 1, "fresh target released and freed once", k);
    for (int i = 0; i < 0x60; ++i) if (i < 0x40 || i >= 0x44) check(self.b[i] == 0x5A, "script object untouched", k);
}

int main()
{
    SetUnhandledExceptionFilter((void*)Crash);
    gameObj[0] = gameVtbl;
    for (int i = 0; i < 800; ++i) gameVtbl[i] = (void*)VirtualTrap;
    for (int i = 0; i < 80; ++i) heroVtbl[i] = heroImplVtbl[i] = implVtbl[i] = (void*)VirtualTrap;
    targetVtbl[0] = (void*)VirtualTrap; heroImpl[0] = heroImplVtbl;
    implObj[0][0] = implVtbl; implObj[1][0] = implVtbl;
    infos[0].DeleteFunc = infos[1].DeleteFunc = DeleteFunc; infos[0].Data = implObj[0]; infos[1].Data = implObj[1];
    heroInfo.DeleteFunc = DeleteFunc; heroInfo.Data = heroImpl;
    hero[0] = heroVtbl; hero[1] = heroImpl; hero[2] = &heroInfo;
    heroVtbl[21] = (void*)H_MsgIsHitBy; implVtbl[11] = (void*)I_GetPThing; implVtbl[75] = (void*)I_IsAlive;
    gameVtbl[7] = (void*)G_NewScriptFrame; gameVtbl[70] = (void*)G_GetHero; gameVtbl[71] = (void*)G_GetHeroTargetedThing;
    gameVtbl[168] = (void*)G_GetHeroStatLevel; gameVtbl[169] = (void*)G_GetHeroStatMax; gameVtbl[228] = (void*)G_IsDPadHeld;
    gameVtbl[241] = (void*)G_SendEntityEvent; gameVtbl[281] = (void*)G_DeactivateQuestLater; gameVtbl[290] = (void*)G_SetQuestAsPersistent;
    gameVtbl[342] = (void*)G_DisplayMiniGameInfo; gameVtbl[343] = (void*)G_UpdateBar; gameVtbl[344] = (void*)G_IsEntityPickPocketable;
    gameVtbl[347] = (void*)G_EntitySetAsPickPocketed; gameVtbl[370] = (void*)G_StartMovieSequence; gameVtbl[379] = (void*)G_PauseAll;
    gameVtbl[395] = (void*)G_IsInMovieSequence; gameVtbl[475] = (void*)G_Facing; gameVtbl[512] = (void*)G_SetCutscene;
    gameVtbl[654] = (void*)G_GetConstantFPS; gameVtbl[655] = (void*)G_GetActiveQuestName;
    static int r0[NRV], r50[NRV], r99[NRV], rneg[NRV];
    for (int i = 0; i < NRV; ++i) { r0[i] = 0; r50[i] = 1250 + 7 * i; r99[i] = 99; rneg[i] = -37 - i; }
    int k = 0;
    const char* Z = "00000000000000000000000000000000000000000000000000000000000000000000000000000000";
    Run("1", "", "", "", "", true, false, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);                     // terminating at the first frame
    for (int t = 0; t < 4; ++t) {
        static const char* tg[4] = { "1", "3", "0", "2" };
        Run("0", "", "", "", tg[t], false, false, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);               // not pickpocketable, terminating
        Run("00", "", "", "", tg[t], false, false, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);              // not pickpocketable: deactivate
        Run("00", "", "", "", tg[t], true, true, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);                // in a movie: deactivate
        Run("0", "", "", "", tg[t], true, true, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);
        Run(Z, "0", "", "1", tg[t], true, false, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);                // button released at once
        Run(Z, "1", "1", "1", tg[t], true, false, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);               // hit
        Run(Z, "", "", "0", tg[t], true, false, 3.0f, 2.0f, 50, 2, 10, 30, r0, ++k);                 // the thing dies
        Run(Z, "", "", "", tg[t], true, false, 1.0f, 2.0f, 0, 9, 9, 4, r0, ++k);                     // completes, never spotted, roll 0
        Run(Z, "", "", "", tg[t], true, false, 1.0f, 2.0f, 0, 9, 9, 4, r99, ++k);                    // completes, roll 99
        Run(Z, "", "", "", tg[t], true, false, 0.5f, 0.25f, 100, 0, 3, 10, r50, ++k);                // spotted every roll
        Run(Z, "1110", "", "", tg[t], true, false, 0.5f, 0.25f, 100, 0, 3, 10, r50, ++k);            // spotted, released inside the spot
        Run(Z, "", "", "", tg[t], true, false, 0.5f, 0.0f, 100, 0, 3, 10, r50, ++k);                 // zero spot time
        Run(Z, "", "", "", tg[t], true, false, -2.0f, 1.0f, 30, 1, 1, 10, rneg, ++k);                // negative duration
        Run(Z, "", "", "1110", tg[t], true, false, 2.0f, 1.0f, 30, 0, 3, 10, r50, ++k);              // dies after three frames
    }
    Run(Z, "", "", "", "13311302", true, false, 0.5f, 0.25f, 50, 0, 3, 10, r50, ++k);                 // target changes: releases
    Run(Z, "", "", "", "3333333333", true, false, 0.5f, 0.25f, 0, 0, 3, 10, r0, ++k);
    Run(Z, "", "", "", "30303", true, false, 0.5f, 0.25f, 0, 0, 3, 10, r0, ++k);
    for (int cut = 2; cut < 70; ++cut) {                                                             // a terminate at every check
        static char ts[80]; for (int i = 0; i < 79; ++i) ts[i] = (i == cut) ? '1' : '0'; ts[79] = 0;
        Run(ts, "", "", "", "3", true, false, 0.5f, 0.25f, 0, 3, 5, 6, r0, ++k);
        Run(ts, "11110", "000001", "", "33", true, false, 0.5f, 0.25f, 100, 1, 5, 6, r50, ++k);
        Run(ts, "", "", "11011", "31", true, false, 0.5f, 0.25f, 60, 1, 5, 6, r50, ++k);
        Run(ts, "", "", "", "3", true, false, 0.5f, 0.25f, 100, 1, 5, 6, r50, ++k);
    }
    unsigned long seed = 47;
    static int rv[NRV];
    static const float durs[8] = { 0.5f, 1.0f, 2.25f, 3.0f, 0.1f, -1.5f, 7.75f, 1.3f };
    static const float spots[6] = { 0.0f, 0.25f, 1.0f, 2.5f, -0.5f, 0.33f };
    for (int r = 0; r < 20000; ++r) {
        static char ts[200], hs[200], is[200], as[200], gs[200];
        for (int i = 0; i < 199; ++i) {
            seed = seed * 1103515245ul + 12345ul; ts[i] = ((seed >> 16) % 71 == 0) ? '1' : '0';
            seed = seed * 1103515245ul + 12345ul; hs[i] = ((seed >> 16) % 29 == 0) ? '0' : '1';
            seed = seed * 1103515245ul + 12345ul; is[i] = ((seed >> 16) % 41 == 0) ? '1' : '0';
            seed = seed * 1103515245ul + 12345ul; as[i] = ((seed >> 16) % 43 == 0) ? '0' : '1';
            seed = seed * 1103515245ul + 12345ul; { unsigned g = (unsigned)((seed >> 16) % 16); gs[i] = g < 9 ? '1' : g < 12 ? '3' : g < 14 ? '2' : '0'; }
        }
        ts[199] = hs[199] = is[199] = as[199] = gs[199] = 0;
        for (int i = 0; i < NRV; ++i) { seed = seed * 1103515245ul + 12345ul; rv[i] = (int)((seed >> 8) % 1000) - 200; }
        seed = seed * 1103515245ul + 12345ul; unsigned v = (unsigned)(seed >> 4);
        long mx = (long)(v % 11), lvl = (long)((v >> 4) % (mx + 1)), f = 1 + (long)((v >> 8) % 12), ch = (long)((v >> 12) % 130) - 10;
        float dur = durs[(v >> 20) % 8], spot = spots[(v >> 23) % 6];
        bool pk = ((v >> 26) % 9) != 0, mv = ((v >> 29) % 9) == 0;
        Run(ts, hs, is, as, gs, pk, mv, dur, spot, ch, lvl, mx, f, rv, 1000 + r);
    }
    if (failures) { printf("00eeaef0_TEST FAIL %d\n", failures); return 1; }
    printf("00eeaef0_TEST PASS\n");
    return 0;
}