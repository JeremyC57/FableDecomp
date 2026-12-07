#ifndef FABLE_ENGINE_CCREATUREACTION_WALKOUTOF_H
#define FABLE_ENGINE_CCREATUREACTION_WALKOUTOF_H
// Hand-written (agent BEH48, 2026-12-07, run uAC3; the landing beh46 ruling 2 form, as BEH47's CCreatureAction_TrollIdle.h): gen_class_headers.py emitted no
// header for this class (FableWin.pdb only; no Ego_r layout). The polymorphic retail class, opt-in only. Retail vftable 0x0128EBA4 (RTTI
// .?AVCCreatureAction_WalkOutOf@@ : CCombatActionBase, ghidra_out/rtti_bases.tsv); the declared slot is this class's only override (ghidra_out/labels_rtti_port.tsv
// names it at its address, PDB spelling); every other slot stays the base's (checked equal to the CCombatActionBase vftable 0x01259E44, slot 0 apart). No data
// members of its own (retail operator new 0x114 = sizeof CCombatActionBase, push 0x114 at 0x00907D00).
// Needs (defined by the including row, above its first #include): the CCombatActionBase / CCreatureActionBase model macros the sibling action headers need.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_VIRTUAL_MODEL
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_WalkOutOf : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x009086F0 ?Clone@CCreatureAction_WalkOutOf@@UBEPAVCCreatureActionBase@@XZ
#ifdef FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_CTOR
    // Declaration only. FableWin.pdb only (one PDB; 0x02B426D0) ??0CCreatureAction_WalkOutOf@@QAE@AAVCThingCreatureBase@@0@Z (public; two parameters, so
    // user-declared), out of line in retail at 0x009083A0 (its own row; called by CCombatSequence_TrollRockAdvance::OnCreate 0x00907D00).
    CCreatureAction_WalkOutOf(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x009083A0
#endif
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_WalkOutOf) == 0x114);
#endif // FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_VIRTUAL_MODEL
#endif // FABLE_ENGINE_CCREATUREACTION_WALKOUTOF_H
