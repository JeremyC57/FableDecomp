// Leaf: ??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@ABV0@@Z
// CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(const CCreatureAction_PlayIntoLoopOutOfAnimation&) -- copy constructor: base copy, the stage / loop settings, then copies of the two animation names
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084C3E0, length 123 bytes (+ int3 padding). Vtable 0x01273B2C.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0, CCharString::CCharString(const CCharString&) @ 0x0099EC30 (twice).
// Shape: `ret 4`; the explicit memberwise copy constructor in declaration order (four dwords, the flag byte, the two strings).

#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
class CCreatureAction_PlayIntoLoopOutOfAnimation : public CCreatureActionBase {   // vtable 0x01273B2C; members = PDB names (PDB +0xb4.. sit 0xc high)
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual bool IsUsingAnimationMovement() const;
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
public:
    long        Stage;                      // +0xa8 EStage
    long        NumberOfTimesToLoop;        // +0xac
    float       AmountOfTimeToLoop;         // +0xb0
    long        FrameToFinish;              // +0xb4
    bool        UseAnimationMovement;       // +0xb8
    CCharString LoopAnimName;               // +0xbc
    CCharString OutOfAnimName;              // +0xc0
    CCreatureAction_PlayIntoLoopOutOfAnimation(const CCreatureAction_PlayIntoLoopOutOfAnimation& other);
};

CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(const CCreatureAction_PlayIntoLoopOutOfAnimation& other)
    : CCreatureActionBase(other)
    , Stage(other.Stage)
    , NumberOfTimesToLoop(other.NumberOfTimesToLoop)
    , AmountOfTimeToLoop(other.AmountOfTimeToLoop)
    , FrameToFinish(other.FrameToFinish)
    , UseAnimationMovement(other.UseAnimationMovement)
    , LoopAnimName(other.LoopAnimName)
    , OutOfAnimName(other.OutOfAnimName)
{
}