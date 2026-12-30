// CTCKraken::SetMode(EKrakenMode mode) -- stores the mode and starts it: the tentacles come up, or the beam and the tentacles go, or the beam starts
// Leaf: ?SetMode@CTCKraken@@AAEXW4EKrakenMode@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FC730, 104 bytes, `ret 4`, jump table of five entries at 0x007FC784.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Unit: tc_kraken.cpp has InitTentaclesOnly 0x007FC6F0, InitTentaclesAndHead 0x007FC710, SetMode, StartLowAttackBeam 0x007FC7A0, StartHighAttackBeam 0x007FC7D0, EndAttackBeam 0x007FC800 and
//   SetPhase 0x007FC820 in this order; SetMode expands the first two, the last four expand SetMode. The file holds the seven; the rows of the other six include it.
// Callees: CreateTentacles 0x007FC210, RaiseSunkenTentacles 0x007FB610, EndHeadEffects 0x007FB150, KillBeamEffect 0x007FB870, KillTentacles 0x007FB1C0, StartBeamEffect 0x007FB6A0;
//   StartLowAttackBeam, StartHighAttackBeam: _ftol2 0x00BFEA70, StartBeamEffect; CMainGameComponent::ConstantFPS 0x01375550.
//   SetPhase: CTCBase::GetWorld 0x00686A70, CTCBoss::SetNextBossPhase 0x007AEDA0, CCombatManager::IsAttacker 0x006E92C0, DeregisterCombatant 0x006ED9C0, RegisterCombatant 0x006EDC50,
//   IS_THING_ALIVE<CIntelligentPointer<CThing>> 0x004CC340.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_ISATTACKER
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
#include "engine/CTCBoss.h"
#include "engine/CTCKraken.h"
#include "engine/ThingAlive.h"
#include "engine/CKrakenDef.h"
#include "engine/CMainGameComponent.h"

void CTCKraken::InitTentaclesOnly()                       // 0x007FC6F0
{
    if (Tentacles.empty())
        CreateTentacles();
    RaiseSunkenTentacles();
    EndHeadEffects();
}

void CTCKraken::InitTentaclesAndHead()                    // 0x007FC710
{
    InitTentaclesOnly();
}

void CTCKraken::SetMode(EKrakenMode mode)
{
    Mode = mode;
    switch (mode) {
    case 1:
        InitTentaclesOnly();
        break;
    case 2:
        InitTentaclesAndHead();
        break;
    case 3:
        KillBeamEffect();
        KillTentacles();
        break;
    case 4:
    case 5:
        StartBeamEffect();
        break;
    }
}

void CTCKraken::StartLowAttackBeam()                      // 0x007FC7A0
{
    DelayBeforeBeam = (long)(PKrakenDef->DelayBeforeLowBeam * CMainGameComponent::GetConstantFPS());
    SetMode((EKrakenMode)4);
}

void CTCKraken::StartHighAttackBeam()                     // 0x007FC7D0
{
    DelayBeforeBeam = (long)(PKrakenDef->DelayBeforeHighBeam * CMainGameComponent::GetConstantFPS());
    SetMode((EKrakenMode)5);
}

void CTCKraken::EndAttackBeam()                           // 0x007FC800
{
    SetMode((EKrakenMode)3);
}

void CTCKraken::SetPhase(EKrakenBossPhase phase)          // 0x007FC820
{
    CCombatManager& combat_manager = GetWorld().GetCombatManager();
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(GetParentThing());
    Phase = phase;
    PTCBoss->SetNextBossPhase(phase, false);
    switch (Phase) {
    case 0:
    case 3:
        if (combat_manager.IsAttacker(creature))
            combat_manager.DeregisterCombatant(creature);
        break;
    case 1:
    case 2:
        if (!combat_manager.IsAttacker(creature)) {
            if (IS_THING_ALIVE(PTarget)) {
                CThingCreatureBase& target = static_cast<CThingCreatureBase&>(*PTarget);
                combat_manager.RegisterCombatant(creature, target, false);
            }
        }
        SetMode((EKrakenMode)1);
        break;
    }
}
