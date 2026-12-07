#ifndef FABLE_ENGINE_CCREATUREACTION_INTERRUPTABLENEARATTACK_H
#define FABLE_ENGINE_CCREATUREACTION_INTERRUPTABLENEARATTACK_H
// Hand-written (agent BEH46, 2026-12-07, run uOC2): gen_class_headers.py emitted no header for this class. The polymorphic retail class, opt-in only.
// Retail vftable 0x01262D94 (RTTI .?AVCCreatureAction_InterruptableNearAttack@@ : CCombatActionBase), 81 slots; the declared slots are this class's
// overrides (ghidra_out/labels_rtti_port.tsv names them at their addresses, PDB spelling); every other slot stays the base's. No data members of its own
// (retail operator new 0x114 = sizeof CCombatActionBase).
// Needs (defined by the including row, above its first #include): the CCombatActionBase / CCreatureActionBase model macros the sibling action headers need.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_VIRTUAL_MODEL
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_InterruptableNearAttack : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F8610 ?Clone@CCreatureAction_InterruptableNearAttack@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x0087C7C0 ?Initialise@CCreatureAction_InterruptableNearAttack@@UAEXXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_INLINE_CTOR
    // FableWin.pdb only (one PDB; 0x02B3F570) ??0CCreatureAction_InterruptableNearAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (public; two
    // parameters, so user-declared). Inline: retail expands it in the OnCreate callers (base ctor with priority 150 and a zeroed CSoundPair, then the
    // vtable 0x01262D94) and keeps the COMDAT copy 0x00906BA0. Needs engine/CSoundPair.h.
    CCreatureAction_InterruptableNearAttack(CThingCreatureBase& creature, CThing& target) : CCombatActionBase(creature, target, 150, CSoundPair()) { }
#endif
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_InterruptableNearAttack) == 0x114);
#endif // FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_VIRTUAL_MODEL
#endif // FABLE_ENGINE_CCREATUREACTION_INTERRUPTABLENEARATTACK_H
