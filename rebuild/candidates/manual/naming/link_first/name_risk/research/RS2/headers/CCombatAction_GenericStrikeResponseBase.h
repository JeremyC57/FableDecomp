#ifndef FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_H
#define FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_H
#include "engine/CCombatActionBase.h"
class C3DVector; class CThing;
// Original TPI0x3bfa3; native setters at134/135 and ctor size148 prove full shape.
class CCombatAction_GenericStrikeResponseBase : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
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
#ifdef FABLE_ONHIT_TEST_ACCESS
    friend class COnHitFixture;
#endif
public:
    virtual ~CCombatAction_GenericStrikeResponseBase();
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_DEFAULTCTOR
    // Retail opt-in (wfE11, row 0x006F5C10): the default constructor, out of line in retail at 0x00867950 (called with no argument by the
    // derived constructors expanded in CCreatureActionBase::StatRegisterClass and by the landed 0x006F5790). Declaration only.
    CCombatAction_GenericStrikeResponseBase();                          // 0x00867950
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
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CCombatAction_GenericStrikeResponseBase)==0x148);
#endif
