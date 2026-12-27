// NScript::CQ_TraderEscortScript::CDarkwoodTrader::Init() -- the Darkwood escort trader's entity-script Init: reset the brain/AI states (brain state 1 when Me's data string is "INFECTED"), the infection count, the incubation and comment timers (banter 60) and the three flags; put a green orb on the mini map, make Me persistent and not following the hero through teleporters, pick the INFECTED_TRADER / SCARED_TRADER / FRIENDLY_TRADER narrator from the data string, and spawn the parent's WatchForPickpocketing thread on Me
// Revisit: inline-depth -- `#pragma inline_depth(0)` stands only around the constructor of CSpawnedFunc1: Fable.exe calls the copy 0x004ABE90 and the destructor
//   0x004AA840 of CScriptThing inside the constructor it expands here, and expands the copy at the call. The natural form (no pragma) and the row flags /d2inlS1..40 and
//   /d2inlT14..200 do not give the function (2026-12-27); same form as the landed 0x00F083A0 (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?Init@CDarkwoodTrader@CQ_TraderEscortScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E04BD0, 826 bytes, plain `ret`; slot 2 (Init) of the entity-script vtable
//   0x012DF424 that the landed CDarkwoodTrader ctor 0x00E01670 stores (slot 1 Main 0x00E07640, slot 4 the landed
//   OnPredicateFail 0x00E01760); Ego_r.pdb / FableWin.pdb ?Init@CDarkwoodTrader@CQ_TraderEscortScript@NScript@@EAEXXZ.
//   The manifest label "Script_Trader_Infection_State" is descriptive only.
// Callees: CScriptThing::GetDataString slot 3 (+0x0c, called virtually on Me), CBasicString<char>::Compare 0x00411570,
//   CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, operator+ 0x0099F570, operator new 0x00BFEA1A,
//   CSpawnedFuncBase(name, id) 0x00CDD450, CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840,
//   CScriptBase::AddSpawnedFunction 0x00CB7E50; CSpawnedFunc1<CQ_TraderEscortScript, CScriptThing> vtable 0x012DF764,
//   CQ_TraderEscortScript::WatchForPickpocketing 0x00E04F10; CTimer::operator=(long) inline: pDSTGame
//   0x0143E8F8 slot 89 SetTimer; Game slots 350 MiniMapAddMarker, 362 EntitySetWillBeUsingNarrator, 477
//   SetThingPersistent, 481 SetEntityAsFollowingHeroThroughTeleporters.
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CQ_TraderEscortScript.h"
#include "engine/CSpawnedFunc1.h"
extern CGameScriptInterfaceBase* pDSTGame;
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_TraderEscortScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_TraderEscortScript* pclass,
    void (NScript::CQ_TraderEscortScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_TraderEscortScript::CDarkwoodTrader::Init()
{
    BrainState = 0;
    CurrentAIState = 0;
    PreviousAIState = 0;
    if (Me.GetDataString() == "INFECTED")
        BrainState = 1;
    Infected = 0;
    IncubationTime = 0;
    GreetedBuddy = false;
    LeadToCamp = false;
    InSafeZone = false;
    RegulateFollowStateComment = 0;
    RegulateBanterComment = 60;
    Game.MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    Game.SetThingPersistent(Me, true);
    Game.SetEntityAsFollowingHeroThroughTeleporters(Me, false);
    if (Me.GetDataString() == "INFECTED")
        Game.EntitySetWillBeUsingNarrator(Me, "INFECTED_TRADER");
    else if (Me.GetDataString() == "SCARED")
        Game.EntitySetWillBeUsingNarrator(Me, "SCARED_TRADER");
    else if (Me.GetDataString() == "FRIENDLY")
        Game.EntitySetWillBeUsingNarrator(Me, "FRIENDLY_TRADER");
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_TraderEscortScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForPickpocketing"), 0, &ParentClass,
            &CQ_TraderEscortScript::WatchForPickpocketing, Me),
        CCharString(""));
}