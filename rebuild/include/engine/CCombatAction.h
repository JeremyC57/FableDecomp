#ifndef FABLE_ENGINE_CCOMBATACTION_H
#define FABLE_ENGINE_CCOMBATACTION_H
// CCombatAction -- the element type of CCombatSequenceBase::CombatActions (std::vector<CCombatAction>): one counted pointer to the
// queued action. Ego_r.pdb type 0x25E53 and FableWin.pdb type 0x2826D: sizeof 8, one public member CreatureAction
// (CCountedPointer<CCombatActionBase>, offset 0); both default and copy constructors, the destructor and operator= are
// "public compiler-generated" in both PDBs, so the class declares none (README "R1 ruled"). Agent BEH42 (2026-12-07): the shared
// header the CCombatSequence_*::OnCreate rows use with CCombatSequenceBase::PushAction(CCombatAction&) 0x008B0B10 (was a row-local
// class in each OnCreate row).
#include "rebuild_abi.h"
#include "engine/CCountedPointer.h"
class CCombatActionBase;
class CCombatAction {
public:
    CCountedPointer<CCombatActionBase> CreatureAction;                   // +0x00
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction) == 0x8);
#endif
