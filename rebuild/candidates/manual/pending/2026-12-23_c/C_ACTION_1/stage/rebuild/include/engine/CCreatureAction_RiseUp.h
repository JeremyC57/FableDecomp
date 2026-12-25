#ifndef FABLE_ENGINE_CCREATUREACTION_RISEUP_H
#define FABLE_ENGINE_CCREATUREACTION_RISEUP_H
// New header (chunk Q19, row 0x008C4FD0 CCreatureAction_ScorpionSummon::CreateBabies): RTTI .?AVCCreatureAction_RiseUp@@
// (vtable 0x01268C9C) : CCombatActionBase. Ego_r.pdb CCreatureAction_RiseUp (sizeof 304 = CCombatActionBase 300 + FaceTarget bool
// +300); retail CCombatActionBase is 0x114, so FaceTarget sits at +0x114 and the class is 0x118 (CreateBabies builds the temporary in a
// 0x118-byte frame block). Ego_r.pdb ??0CCreatureAction_RiseUp@@QAE@AAVCThingCreatureBase@@@Z (retail 0x008BD880, out of line,
// `ret 4`; the two-argument (CThingCreatureBase&, CThing&) overload is the other Ego_r ctor). No user-declared destructor: the
// temporary's compiler-generated destructor calls ~CCombatActionBase 0x0062E900 (0x008C5249). Needs engine/CCombatActionBase.h
// (FABLE_RETAIL_CCREATUREACTIONBASE). No default path: the header is only included by rows that need the class.
#include "engine/CCombatActionBase.h"
class CThingCreatureBase;
class CThing;
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
class CCreatureActionBase;
#endif
class CCreatureAction_RiseUp : public CCombatActionBase {
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual void PerformAction();
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
#endif
public:
    CCreatureAction_RiseUp(CThingCreatureBase& creature);                    // 0x008BD880
    CCreatureAction_RiseUp(CThingCreatureBase& creature, CThing& target);    // (Ego_r; not bound here)
#ifdef FABLE_RETAIL_RISE_REMOVE_UNDERGROUND_PASS33
protected:
    void RemoveUndergroundMode();
#endif
private:
    bool FaceTarget;                                                         // +0x114 (Ego_r +300)
#ifdef FABLE_RETAIL_CCREATUREACTION_RISEUP_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x0074DB40: ?IsKnockdownStrike@CCreatureAction_RiseUp@@UBE_NXZ (FableWin.pdb)
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
    virtual bool IsKnockdownStrike() const;
#endif
    // 0x0074DB50: ?IsBlockable@CCreatureAction_RiseUp@@UBE_NXZ (FableWin.pdb)
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
    virtual bool IsBlockable() const;
#endif
    // 0x0074DB60: ?IsToEvadeAllHits@CCreatureAction_RiseUp@@UBE_NXZ (FableWin.pdb)
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
    virtual bool IsToEvadeAllHits() const;
#endif
    // 0x0074DB80: ?GetAnimationTransitionInTime@CCreatureAction_RiseUp@@UBEJXZ (FableWin.pdb)
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
    virtual long GetAnimationTransitionInTime() const;
#endif
private:
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_RISEUP_RTTI_DECLS2
    // Opt-in (PLAN5 agent A, E3, round 20): declarations only, no layout change, off by default. Each overrides a virtual its base chain
    // declares (engine/CCreatureActionBase.h retail branch / engine/CCombatActionBase.h MELEE_OWN_VIRTUALS): no new slot.
    // 0x0074DB90: ?IsOverrideableByActionOfSamePriority@CCreatureAction_RiseUp@@UBE_NXZ (FableWin.pdb), base CCreatureActionBase
    // 0x008B76A0: ?PerformAction@CCreatureAction_RiseUp@@UAEXXZ (FableWin.pdb), base CCreatureActionBase::PerformAction (pure) / CCombatActionBase
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
    virtual bool IsOverrideableByActionOfSamePriority() const;
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
    virtual void PerformAction();
#endif
private:
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CCreatureAction_RiseUp) == 0x118);
#endif // FABLE_ENGINE_CCREATUREACTION_RISEUP_H
