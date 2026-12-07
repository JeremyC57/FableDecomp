#ifndef FABLE_ENGINE_CCREATUREACTION_TROLLIDLE_H
#define FABLE_ENGINE_CCREATUREACTION_TROLLIDLE_H
// Hand-written (agent BEH47, 2026-12-07, run uON4; the landing beh46 ruling 2 form): gen_class_headers.py emitted no header for this class. The polymorphic
// retail class, opt-in only. Retail vftable 0x0128E79C (RTTI .?AVCCreatureAction_TrollIdle@@ : CCombatActionBase, ghidra_out/rtti_bases.tsv); the declared slots
// are this class's overrides (ghidra_out/labels_rtti_port.tsv names them at their addresses, PDB spelling); every other slot stays the base's. No data
// members of its own (retail operator new 0x114 = sizeof CCombatActionBase, push 0x114 at 0x00907EC0).
// Needs (defined by the including row, above its first #include): the CCombatActionBase / CCreatureActionBase model macros the sibling action headers need.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CCREATUREACTION_TROLLIDLE_VIRTUAL_MODEL
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_TrollIdle : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x00908660 ?Clone@CCreatureAction_TrollIdle@@UBEPAVCCreatureActionBase@@XZ
#ifdef FABLE_RETAIL_CCREATUREACTION_TROLLIDLE_CTOR
    // Declaration only. FableWin.pdb only (one PDB; 0x02B42F00) ??0CCreatureAction_TrollIdle@@QAE@AAVCThingCreatureBase@@0@Z (public; two parameters, so user-declared),
    // out of line in retail at 0x00908270. The ctor row's landed self is still the pointer form (NAME_FIXES lead).
    CCreatureAction_TrollIdle(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x00908270
#endif
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_TrollIdle) == 0x114);
#endif // FABLE_RETAIL_CCREATUREACTION_TROLLIDLE_VIRTUAL_MODEL
#endif // FABLE_ENGINE_CCREATUREACTION_TROLLIDLE_H
