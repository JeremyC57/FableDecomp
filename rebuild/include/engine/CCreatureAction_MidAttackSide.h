#ifndef FABLE_ENGINE_CCREATUREACTION_MIDATTACKSIDE_H
#define FABLE_ENGINE_CCREATUREACTION_MIDATTACKSIDE_H
#ifdef FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_PROTOTYPE
// Overlay opt-in (wfE11, row 0x006F5C10 CCreatureActionBase::StatRegisterClass): the polymorphic class as the registration
// prototype `new CCreatureAction_MidAttackSide` builds it: RTTI base CCombatActionBase; default ctor out of line at 0x008B81E0;
// operator new size 0x114 at the call site.
#include "engine/CCombatActionBase.h"
class CCreatureAction_MidAttackSide : public CCombatActionBase {
public:
    CCreatureAction_MidAttackSide();                                   // 0x008B81E0
#ifdef FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_CTOR
    // Opt-in (agent BEH47, 2026-12-07, run uON4): declaration only, no layout change. Ego_r.pdb + FableWin.pdb
    // ??0CCreatureAction_MidAttackSide@@QAE@AAVCThingCreatureBase@@0@Z (public; user-declared). The ctor row is ported to this form (agent BEH48, run uAC5).
    CCreatureAction_MidAttackSide(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x008B8200
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_OVERRIDES
    // Opt-in (agent BEH48, 2026-12-07, run uAC5, row 0x008B8200): declarations only, no layout change, no new slot. The class's two overrides of retail
    // vftable 0x0127AB3C (every other slot, slot 0 apart, equals the CCombatActionBase vftable 0x01259E44), so the out-of-line ctor emits retail's vftable:
    // slot 11 0x008B8940 ?Clone@CCreatureAction_MidAttackSide@@UBEPAVCCreatureActionBase@@XZ and slot 12 0x008B6AD0 ?Initialise@CCreatureAction_MidAttackSide@@UAEXXZ
    // (Ego_r.pdb + FableWin.pdb; labels_rtti_port). Needs the CCombatActionBase model that declares both virtuals (FABLE_RETAIL_CCOMBATACTIONBASE_MELEE, _INITIALISE).
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x008B8940
    virtual void Initialise();                                            // slot 12 0x008B6AD0
#endif
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CCreatureAction_MidAttackSide) == 0x114);   // pinned at its old line (BEH47)
#else
// CCreatureAction_MidAttackSide (new, chunk Q12): RTTI .?AVCCreatureAction_MidAttackSide@@ : CCombatActionBase (ghidra_out/rtti_bases.tsv),
// no members of its own (Ego_r.pdb 300 bytes = CCombatActionBase; retail 0x114). Initialise is vtable slot 0x0127AB6C's entry
// 0x008B6AD0 (Ego_r.pdb / FableWin.pdb ?Initialise@CCreatureAction_MidAttackSide@@UAEXXZ). Includers define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
// and FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE and include engine/CCombatActionBase.h first.
class CCreatureAction_MidAttackSide : public CCombatActionBase {
public:
    virtual void Initialise();                                           // 0x008B6AD0
};
FABLE_STATIC_ASSERT_AT(11, sizeof(CCreatureAction_MidAttackSide) == 0x114);
#endif // FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_PROTOTYPE
#endif
