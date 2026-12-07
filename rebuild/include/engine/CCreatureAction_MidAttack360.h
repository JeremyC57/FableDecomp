#ifndef FABLE_ENGINE_CCREATUREACTION_MIDATTACK360_H
#define FABLE_ENGINE_CCREATUREACTION_MIDATTACK360_H
// Hand-written (agent BEH47, 2026-12-07, run uON4; the landing beh46 ruling 2 form): gen_class_headers.py emitted no header for this class. The polymorphic
// retail class, opt-in only. Retail vftable 0x0128EFD4 (RTTI .?AVCCreatureAction_MidAttack360@@ : CCombatActionBase, ghidra_out/rtti_bases.tsv); the declared slots
// are this class's overrides (ghidra_out/labels_rtti_port.tsv names them at their addresses, PDB spelling); every other slot stays the base's. No data
// members of its own (retail operator new 0x114 = sizeof CCombatActionBase, push 0x114 at 0x00909DA0).
// Needs (defined by the including row, above its first #include): the CCombatActionBase / CCreatureActionBase model macros the sibling action headers need.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CCREATUREACTION_MIDATTACK360_VIRTUAL_MODEL
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_MidAttack360 : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x0090A810 ?Clone@CCreatureAction_MidAttack360@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008B6690 ?Initialise@CCreatureAction_MidAttack360@@UAEXXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_MIDATTACK360_CTOR
    // Declaration only. Ego_r.pdb (0x00930D90) + FableWin.pdb (0x02B440E0) ??0CCreatureAction_MidAttack360@@QAE@AAVCThingCreatureBase@@0@Z (public; two parameters, so user-declared),
    // out of line in retail at 0x0090A700. The ctor row's landed self is still the pointer form (NAME_FIXES lead).
    CCreatureAction_MidAttack360(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x0090A700
#endif
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_MidAttack360) == 0x114);
#endif // FABLE_RETAIL_CCREATUREACTION_MIDATTACK360_VIRTUAL_MODEL
#endif // FABLE_ENGINE_CCREATUREACTION_MIDATTACK360_H
