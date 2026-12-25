#ifndef FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_H
#define FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_H
#include "engine/CCombatActionBase.h"
// Original TPI0x3bfa3; native setters at134/135 and ctor size148 prove full shape.
#ifdef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
class C3DVector; class CThing;
#endif
class CCombatAction_GenericStrikeResponseBase : public CCombatActionBase {
#ifdef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CCombatAction_GenericStrikeResponseBase();
    CCombatAction_GenericStrikeResponseBase(CThingCreatureBase &, const CThing *, const C3DVector &, const C3DVector &);
public:
    virtual void Initialise();
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual void FrameUpdate();
    virtual bool IsActionReadyForInterruption() const;
    virtual void FinishAction();
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const;
    virtual void SetHitter(const CThing &);
    virtual void SetHitDirection(C3DVector);
    virtual void SetHitPosition(C3DVector);
protected:
    virtual bool IsUsingAnimationMovement() const;
private:
#endif
#ifdef FABLE_ONHIT_TEST_ACCESS
    friend class COnHitFixture;
#endif
public:
#ifndef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_IMPLICIT_DTOR   // off by default (account C, 2026-12-25): Fable.exe has no destructor of its own here, the compiler writes 0x0066A4F0 (and 0x0066A510 for the derived class)
    virtual ~CCombatAction_GenericStrikeResponseBase();
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_DEFAULTCTOR
    // Retail opt-in (wfE11, row 0x006F5C10): the default constructor, out of line in retail at 0x00867950 (called with no argument by the
    // derived constructors expanded in CCreatureActionBase::StatRegisterClass and by the landed 0x006F5790). Declaration only.
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
    CCombatAction_GenericStrikeResponseBase();                          // 0x00867950
#endif
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_COPYCTOR
    // Off by default (account C, 2026-12-25): the copy constructor, out of line in Fable.exe (0x006F83C0); the Clone functions of the derived classes call it.
    CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase& other);
#endif
    void SetMoveOnHitOverride(bool b) { MoveOnHitOverride=b; }
    void SetCreateDustEffect(bool b) { CreateDustEffect=b; }
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
    // Retail opt-in (wf20, row 0x008C12D0 CCombatAction_StrikeResponseJackOfBladesIntoRush::Initialise): Ego_r.pdb
    // ?Initialise@CCombatAction_GenericStrikeResponseBase@@UAEXXZ (0x00865F40, called directly by the derived Initialise) and the
    // Ego_r.pdb member types PThingThatHit CIntelligentPointer<const CThing> (+0x114 retail), PointOfHit / DirectionOfHit C3DVector
    // (+0x11C / +0x128). Same layout as the opaque default. Needs engine/CIntelligentPointer.h (FABLE_RETAIL_CINTELLIGENTPOINTER),
    // engine/C3DVector.h and CCombatActionBase's Initialise declaration (FABLE_RETAIL_CCOMBATACTIONBASE_RECOVER) first.
public:
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
    virtual void Initialise();                                           // 0x00865F40
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_FINISHACTION
    // NF74 opt-in (row 0x008C2550 CCombatAction_StrikeResponseJackOfBladesIntoRush::FinishAction): Ego_r.pdb / FableWin.pdb
    // ?FinishAction@CCombatAction_GenericStrikeResponseBase@@UAEXXZ (0x008663D0, called directly by the derived FinishAction).
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
    virtual void FinishAction();                                         // 0x008663D0
#endif
#endif
protected:
    CIntelligentPointer<const CThing> PThingThatHit;                     // +0x114
    C3DVector PointOfHit,DirectionOfHit;                                 // +0x11C, +0x128
#else
protected:
    unsigned char PThingThatHit[8],PointOfHit[12],DirectionOfHit[12];
#endif
    bool MoveOnHitOverride,CreateDustEffect;
    long FrameForDust;
#ifdef FABLE_RETAIL_GENERIC_STRIKE_RESPONSE_PASS29
    C3DVector DustTravelDirection;
#else
    unsigned char DustTravelDirection[12];
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x006F56B0: ?GetAnimationTransitionInTime@CCombatAction_GenericStrikeResponseBase@@UBEJXZ (FableWin.pdb)
public:
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
    virtual long GetAnimationTransitionInTime() const;
#endif
    // 0x00865E00: ?IsToCauseRecoil@CCombatAction_GenericStrikeResponseBase@@UBE_NXZ (Ego_r.pdb + FableWin.pdb)
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
    virtual bool IsToCauseRecoil() const;
#endif
protected:
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISUSINGANIMATIONMOVEMENT
    // Opt-in (agent DEF10, 2026-12-06, row 0x006F5700): declaration only, no layout change. Ego_r.pdb (0x0071BC70) + FableWin.pdb (0x023F2050)
    // ?IsUsingAnimationMovement@CCombatAction_GenericStrikeResponseBase@@MBE_NXZ (protected, const); it overrides CCombatActionBase's
    // IsUsingAnimationMovement (retail vftable slot; the body tail-calls CCombatActionBase::IsUsingAnimationMovement 0x008562F0): no new slot.
protected:
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
    virtual bool IsUsingAnimationMovement() const;
#endif
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISALWAYSPHYSICSPUSHABLE
    // Opt-in (agent BEH50, 2026-12-07, run uDS; landing beh48 DERIVED_skipped_multitarget): declaration only, no layout change, no new slot. Ego_r.pdb 0x0083B850 +
    // FableWin.pdb 0x0281DCF0 ?IsAlwaysPhysicsPushableBySelfAvoidance@CCombatAction_GenericStrikeResponseBase@@UBE_NXZ (public virtual const;
    // 0x00865B50), so the derived prototype vftables row 0x006F5C10 emits inherit it at slot 33, as retail.
public:
#ifndef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const;         // slot 33, 0x00865B50
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CCombatAction_GenericStrikeResponseBase)==0x148);
#endif
