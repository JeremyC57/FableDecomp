#ifndef FABLE_ENGINE_CCREATUREACTION_INTERRUPTABLENEARATTACK_H
#define FABLE_ENGINE_CCREATUREACTION_INTERRUPTABLENEARATTACK_H
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLENEARATTACK
#ifndef FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#endif
#endif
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
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLENEARATTACK
class CCreatureActionBase;
#endif
class CCreatureAction_InterruptableNearAttack : public CCombatActionBase {
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLENEARATTACK
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual void Initialise();
    virtual CCreatureActionBase *Clone() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLENEARATTACK
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F8610 ?Clone@CCreatureAction_InterruptableNearAttack@@UBEPAVCCreatureActionBase@@XZ
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLENEARATTACK
    virtual void Initialise();                                            // slot 12 0x0087C7C0 ?Initialise@CCreatureAction_InterruptableNearAttack@@UAEXXZ
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_INLINE_CTOR
    // FableWin.pdb only (one PDB; 0x02B3F570) ??0CCreatureAction_InterruptableNearAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (public; two
    // parameters, so user-declared). Inline: retail expands it in the OnCreate callers (base ctor with priority 150 and a zeroed CSoundPair, then the
    // vtable 0x01262D94) and keeps the COMDAT copy 0x00906BA0. Needs engine/CSoundPair.h.
    CCreatureAction_InterruptableNearAttack(CThingCreatureBase& creature, CThing& target) : CCombatActionBase(creature, target, 150, CSoundPair()) { }
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_CTOR
    // Opt-in (agent BEH48, 2026-12-07, run uNA2, row 0x00906BA0): declaration only, no layout change; not with _INLINE_CTOR. The same FableWin.pdb
    // constructor (one PDB; 0x02B3F570) for the row that defines retail's out-of-line COMDAT copy 0x00906BA0 (the BEH45 LeapBack `_CTOR` form).
    CCreatureAction_InterruptableNearAttack(CThingCreatureBase& creature, CThing& target);   // 0x00906BA0
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_DEFAULT_CTOR
    // Opt-in (agent BEH48, 2026-12-07, run uNA2, row 0x006F5C10 CCreatureActionBase::StatRegisterClass): no layout change. FableWin.pdb only (one PDB;
    // 0x023F2AE0) ??0CCreatureAction_InterruptableNearAttack@@QAE@XZ (public). Inline: the registration prototype `new CCreatureAction_InterruptableNearAttack`
    // expands it (the protected CCombatActionBase(long) 0x00857E40 with priority 150, then the vtable 0x01262D94), as the sibling `_PROTOTYPE` headers'
    // default ctors. Needs FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR (or _PRIORITYCTOR).
    CCreatureAction_InterruptableNearAttack() : CCombatActionBase(150) { }
#endif
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CCreatureAction_InterruptableNearAttack) == 0x114);   // pinned at its old line (BEH48)
#endif // FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_VIRTUAL_MODEL
#endif // FABLE_ENGINE_CCREATUREACTION_INTERRUPTABLENEARATTACK_H
