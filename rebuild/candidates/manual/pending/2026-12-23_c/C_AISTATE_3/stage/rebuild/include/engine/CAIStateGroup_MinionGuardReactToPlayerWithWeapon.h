#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_H
#ifdef FABLE_RETAIL_GUARD_PLAYER_WEAPON_PASS32
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
class CThingPlayerCreature;

// Ego_r ai_state_group_minion_guard_react_to_player_with_weapon.obj and both class records.
class CAIStateGroup_MinionGuardReactToPlayerWithWeapon : public CAIStateGroupBase {
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FF418), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_MinionGuardReactToPlayerWithWeapon();
#endif
    virtual void Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&);
    virtual bool IsRunnable();
    virtual void Update();
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();
private:
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_UPDATE
    // Opt-in (row 0x0093A080 Update): the three private members it calls (Ego_r.pdb, FableWin.pdb). Declarations only: no layout change.
    bool IsAnotherGuardAdmonishingPlayer();                              // 0x00939D00
    bool CheckForOtherGuardsNewWarning();                                // 0x00939D70
    void RemoveMessageEventsAdded();                                     // 0x00939DD0
#endif
    bool IsPlayerCarryingWeapon() const;
    long NumberOfTimesPlayerTold;
    unsigned long FrameLastToldPlayer;
    unsigned long LastMessageHeard;
    CIntelligentPointer<CThingPlayerCreature> Player;
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CAIStateGroup_MinionGuardReactToPlayerWithWeapon) == 0x28);
#endif
#endif
