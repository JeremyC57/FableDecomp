// NScript::CV_FisticuffsClubScript::ActivateFisticuffsAtNight() -- the punch club runs only at night: turn off
// V_FisticuffsClubOnlyAtNight if it is active, then each frame wait for the club's hours (FC_StartTimeOfDay..FC_EndTimeOfDay); outside
// Knothole Glade (when it is not a punch club) reset the club, find the FisticuffsClubRing and, once the region is known, spawn six
// FisticuffsMember fighters ("Fighter1".."Fighter6") and the leader ("Tyler") at a hidden FighterAppearsHere marker (else at
// FisticuffsUseThis) and attach them to V_FisticuffsClubOnlyAtNight; while it is night, restart that quest if the ring is gone. Then
// wait for daylight (or Knothole Glade), close the club, wait until every member, Tyler and RingFighter is dead and the hero has left.
// Leaf: ?ActivateFisticuffsAtNight@CV_FisticuffsClubScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E83D50, 2948 bytes, thiscall, plain `ret`, no EH frame; ebp = 0, [esp+0x14] = the temporaries'
//   destruction flags (bits 1/2/4/8, one per KnotholeGlade test).
// Identity: Ego_r.pdb + FableWin.pdb ?ActivateFisticuffsAtNight@CV_FisticuffsClubScript@NScript@@QAEXXZ (declared in
//   engine/NScript_CV_FisticuffsClubScript.h).
// Callees: CScriptThing ctor 0x006E7B40 / operator= 0x008AB980 / IsAlive 0x004AB130 (slot 75) / ~CScriptThing 0x004AA840 (inline at the
//   loop-end exit), CBaseClass ctor 0x0099A2D0 / dtor 0x0099A2E0, CTimer dtor 0x00CD4470 (inline elsewhere, through pDSTGame 0x0143E8F8
//   slots 87-89), CCharString 0x0099EBF0 / 0x0099EAE0, operator+(const char*, const CCharString&) 0x0099F690, GFIntToCharString
//   0x0099F830, IsActiveThreadTerminating 0x00CB7940, IsDistanceBetweenThingsOver 0x00CBE3EA, AreAllThingsInVectorDead 0x00CBED00,
//   vector<CScriptThing>::~vector 0x008AC970; the class's InitialiseVariables 0x00E82650, GetFighterName 0x00E848E0, GetLeaderName
//   0x00E84980, IsKnotholeGladeNotAPunchClub 0x00E84A20; through the interface (+0x40) slots 7, 12, 70, 72, 74, 75, 92, 278, 280, 284,
//   421, 465, 650; CScriptThing slots 4 SetDataString and 6 GetPos (inline wrappers, NullCoord 0x0143E8E0).
// Layout: engine/NScript_CV_FisticuffsClubScript.h: RelevantRegion +0x48, HeroInFisticuffsClub +0x53, FisticuffsActive +0x8E;
//   engine/CScriptDef.h FC_StartTimeOfDay +0x610 / FC_EndTimeOfDay +0x614.
// Shape: generated-script form (a terminate check before each statement); the endless loop and the fighter loop are in the generated
//   FOR form `if (false) {} else for (...)` (GOTCHAS, T1B8): with plain `for`s VC7.1 expands spawn.IsAlive() and the ring-block exits'
//   ~CTimer inline (2964 v 2948); with both guards the per-site split is retail's. The fighter counter is declared before `spawn`
//   (retail zeroes edi before the spawn ctor call). Retail calls the night loop's ring.IsAlive() through the vptr (0x00E8435A: a
//   by-value local is devirtualized), written as the reference expression the landed 0x00D6A560 uses.
// Inferred: the two generated FOR guards (byte evidence: the per-site inline split, 2964 v 2948 with either guard alone); `long fighters`
//   declared before `spawn` (retail 0x00E83FFF `xor edi,edi` before the ctor call 0x00E84001; after it the two swap); the fighter
//   loop's in-range arm `{ if (IsActiveThreadTerminating()) return; }` with no statement (retail 0x00E840BD..0x00E840CC: check, then jmp
//   past the FisticuffsUseThis fallback); the night loop's ring test as a reference expression (retail 0x00E8435A vptr call).
// Names: GetLeaderName is the Ego_r.pdb + FableWin.pdb spelling of 0x00E84980 (the landed row's self is the made-up GetChampionName;
//   NAME_FIXES.tsv). Local names are descriptive (ring, timer, spawn, fighter, tyler, members, fighters).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/NScript_CV_FisticuffsClubScript.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_thing_predicates.h"
#include "engine/fable_script_text.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/CTimer.h"
extern CDefPointer<const CScriptDef> pGlobalScriptDef;     // 0x0143E90C
extern CGameScriptInterfaceBase* pDSTGame;                 // 0x0143E8F8
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
inline void CScriptThing::SetDataString(const CCharString& data) { CScriptThing* imp = PImp.Data; if (imp) imp->SetDataString(data); }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }

void NScript::CV_FisticuffsClubScript::ActivateFisticuffsAtNight()
{
    CScriptThing ring;
    CTimer timer;
    timer = 5;
    if (Game->IsQuestActive("V_FisticuffsClubOnlyAtNight")) {
        if (IsActiveThreadTerminating()) return;
        Game->DeactivateQuest("V_FisticuffsClubOnlyAtNight", 0);
    }
    if (false) {} else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return;
        while (!Game->IsTimeOfDayBetween(pGlobalScriptDef->FC_StartTimeOfDay, pGlobalScriptDef->FC_EndTimeOfDay)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        if (Game->IsRegionLoaded("KnotholeGlade") && IsKnotholeGladeNotAPunchClub()) {
            if (IsActiveThreadTerminating()) return;
        } else {
            if (IsActiveThreadTerminating()) return;
            InitialiseVariables();
            FisticuffsActive = true;
            ring = Game->GetThingWithScriptName("FisticuffsClubRing");
            if (ring.IsAlive()) {
                if (IsActiveThreadTerminating()) return;
                while (RelevantRegion == NOT_GOT_REGION) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return;
                }
                if (IsActiveThreadTerminating()) return;
                if (!FisticuffsActive) {
                    if (IsActiveThreadTerminating()) return;
                    FisticuffsActive = true;
                }
                long fighters = 0;
                CScriptThing spawn;
                if (false) {} else for (; fighters < 6; ) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return;
                    spawn = Game->GetRandomThingWithScriptName("FighterAppearsHere");
                    if (spawn.IsAlive() && !Game->IsCameraPosOnScreen(spawn.GetPos()) && IsDistanceBetweenThingsOver(spawn, Game->GetHero(), 20.0f)) {
                        if (IsActiveThreadTerminating()) return;
                    } else {
                        if (IsActiveThreadTerminating()) return;
                        spawn = Game->GetRandomThingWithScriptName("FisticuffsUseThis");
                    }
                    CScriptThing fighter = Game->CreateCreatureNearby(GetFighterName(), spawn.GetPos(), 3.0f, "FisticuffsMember", false);
                    ++fighters;
                    fighter.SetDataString("Fighter" + GFIntToCharString(fighters));
                    Game->EntityAttachToScript(fighter, "V_FisticuffsClubOnlyAtNight");
                }
                if (IsActiveThreadTerminating()) return;
                spawn = Game->GetRandomThingWithScriptName("FisticuffsUseThis");
                CScriptThing tyler = Game->CreateCreatureNearby(GetLeaderName(), spawn.GetPos(), 3.0f, "Tyler", false);
                Game->EntityAttachToScript(tyler, "V_FisticuffsClubOnlyAtNight");
                while (Game->IsTimeOfDayBetween(pGlobalScriptDef->FC_StartTimeOfDay, pGlobalScriptDef->FC_EndTimeOfDay)) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return;
                    if (!reinterpret_cast<const CScriptThing&>(ring).IsAlive()) {
                        if (IsActiveThreadTerminating()) return;
                        Game->DeactivateQuest("V_FisticuffsClubOnlyAtNight", 0);
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) return;
                        Game->ActivateQuestWithoutLoadingResources("V_FisticuffsClubOnlyAtNight");
                        break;
                    }
                }
                if (IsActiveThreadTerminating()) return;
            } else {
                if (IsActiveThreadTerminating()) return;
                Game->ActivateQuestWithoutLoadingResources("V_FisticuffsClubOnlyAtNight");
            }
        }
        while (Game->IsTimeOfDayBetween(pGlobalScriptDef->FC_StartTimeOfDay, pGlobalScriptDef->FC_EndTimeOfDay)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
            if (Game->IsRegionLoaded("KnotholeGlade") && IsKnotholeGladeNotAPunchClub()) {
                if (IsActiveThreadTerminating()) return;
                break;
            }
        }
        if (IsActiveThreadTerminating()) return;
        if (FisticuffsActive && Game->IsRegionLoaded("KnotholeGlade") && IsKnotholeGladeNotAPunchClub()) {
            if (IsActiveThreadTerminating()) return;
            FisticuffsActive = false;
            Game->DeactivateQuest("V_FisticuffsClubOnlyAtNight", 0);
            while (Game->IsRegionLoaded("KnotholeGlade") && IsKnotholeGladeNotAPunchClub()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
        } else {
            if (IsActiveThreadTerminating()) return;
            FisticuffsActive = false;
            std::vector<CScriptThing> members;
            Game->GetAllThingsWithScriptName("FisticuffsMember", members);
            Game->GetAllThingsWithScriptName("Tyler", members);
            Game->GetAllThingsWithScriptName("RingFighter", members);
            while (!AreAllThingsInVectorDead(members)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
            Game->DeactivateQuest("V_FisticuffsClubOnlyAtNight", 0);
            while (HeroInFisticuffsClub) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
        }
    }
}