#ifndef FABLE_ENGINE_CCREATUREACTION_GETUPFROMSITTING_H
#define FABLE_ENGINE_CCREATUREACTION_GETUPFROMSITTING_H
// CCreatureAction_GetUpFromSitting (new shared header, chunk 1010b, row 0x008A8C60 CGameScriptInterface::EntitySetAsSittingOnFloor):
// the creature action that plays a sitting creature's stand-up animation. RTTI .?AVCCreatureAction_GetUpFromSitting@@ :
// CCombatActionBase : CCreatureActionBase : CBaseObject : CBaseClass (ghidra_out/rtti_bases.tsv). Retail vtable slots
// (rebuild/manifest/rtti-vtables.tsv): 0 scalar deleting dtor 0x008601F0, 3 PerformAction 0x008B79A0, 11 Clone 0x00860290, 12
// 0x008B7920, 49/50/59/68 further overrides. Ctor Ego_r.pdb / FableWin.pdb
// ??0CCreatureAction_GetUpFromSitting@@QAE@AAVCThingCreatureBase@@ABVCCharString@@J_N@Z (retail 0x00860150, `ret 10h`). The dtor
// is the implicit one: 0x008A8E1D calls ~CCombatActionBase 0x0062E900 straight on the temporary.
// Members (Ego_r.pdb SittingMode +0x12C / RemoveOnPerformAction +0x130 on the 0x12C Ego_r base) sit on the retail 0x114
// CCombatActionBase at +0x114 / +0x118; size 0x11C (the temporary at [esp+20h] fills 0x008A8C60's 0x12C frame).
#include "rebuild_abi.h"
#include "engine/CCombatActionBase.h"
class CThingCreatureBase;
class CCharString;
class CCreatureAction_GetUpFromSitting : public CCombatActionBase {
public:
    CCreatureAction_GetUpFromSitting(CThingCreatureBase& creature, const CCharString& animation, long sittingMode,
                                     bool removeOnPerformAction);        // 0x00860150
    virtual void PerformAction();                                        // slot 3  0x008B79A0
#ifdef FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
    // Opt-in (NF323, 2026-11-24, NF320 Q1 / NF309 Q2): the retail vftable 0x01276C2C as the Clone TU must emit it. Clone in its PDB
    // access (public: Ego_r.pdb + FableWin.pdb + the RTTI-port label ?Clone@CCreatureAction_GetUpFromSitting@@UBEPAVCCreatureActionBase@@XZ;
    // the #else branch keeps the old protected line), plus the overrides the class model lacked. Declarations only; each overrides the
    // base virtual at the same slot (no new slot). RTTI-port label + PDB name sets:
    //   slot 12 = 0x008B7920 ?Initialise@CCreatureAction_GetUpFromSitting@@UAEXXZ (FableWin.pdb, Ego_r.pdb)
    //   slot 49 = 0x008601B0 ?IsPreventingNormalMovement@CCreatureAction_GetUpFromSitting@@UBE_NXZ (FableWin.pdb)
    //   slot 50 = 0x008601C0 ?IsPreventingLookTurning@CCreatureAction_GetUpFromSitting@@UBE_NXZ (FableWin.pdb)
    //   slot 59 = 0x008601D0 ?IsMovementUsingPhysics@CCreatureAction_GetUpFromSitting@@UBE_NXZ (FableWin.pdb)
    //   slot 68 = 0x008B6530 ?OnAnimationLoaded@CCreatureAction_GetUpFromSitting@@UAEXXZ (FableWin.pdb, Ego_r.pdb)
public:
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x00860290
    virtual void Initialise();                                           // slot 12 0x008B7920
    virtual bool IsPreventingNormalMovement() const;                     // slot 49 0x008601B0
    virtual bool IsPreventingLookTurning() const;                        // slot 50 0x008601C0
    virtual bool IsMovementUsingPhysics() const;                         // slot 59 0x008601D0
    virtual void OnAnimationLoaded();                                    // slot 68 0x008B6530
#else
protected:
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x00860290
#endif
private:
    long SittingMode;                                                    // +0x114
    bool RemoveOnPerformAction;                                          // +0x118
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CCreatureAction_GetUpFromSitting) == 0x11c);
#ifdef FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
// NF86 opt-in (round 7, q11102 / q11120, rows 0x00860150 and 0x0085FF10): the one shared body of the 4-argument constructor
// ??0CCreatureAction_GetUpFromSitting@@QAE@AAVCThingCreatureBase@@ABVCCharString@@J_N@Z (retail 0x00860150, `ret 10h`), defined `inline`
// so every TU that calls it out of line emits a pick-any COMDAT (selection 2) and no TU defines a strong copy: the base
// CCombatActionBase(creature, 50, CSoundPair()) 0x00858030, SittingMode / RemoveOnPerformAction, the own vtable 0x01276C2C, then
// CCombatActionBase::SetCombatAnimation 0x008574D0. Retail's GetUpFromSitting TU (0x0085FF10) calls it on a temporary and expands it on a
// named local. Needs engine/CSoundPair.h and FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR + _SETCOMBATANIMATION. Body only: no layout change.
#include "engine/CSoundPair.h"
inline CCreatureAction_GetUpFromSitting::CCreatureAction_GetUpFromSitting(CThingCreatureBase& creature, const CCharString& animation,
                                                                          long sittingMode, bool removeOnPerformAction)
#ifdef FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_SOUNDARG
    // The original constructor at FableWin 02832ED0 passes zero to CSoundPair.
    : CCombatActionBase(creature, 0x32, CSoundPair(0))
#else
    : CCombatActionBase(creature, 0x32, CSoundPair())
#endif
    , SittingMode(sittingMode)
    , RemoveOnPerformAction(removeOnPerformAction)
{
    SetCombatAnimation(animation);
}
#endif
#endif // FABLE_ENGINE_CCREATUREACTION_GETUPFROMSITTING_H
