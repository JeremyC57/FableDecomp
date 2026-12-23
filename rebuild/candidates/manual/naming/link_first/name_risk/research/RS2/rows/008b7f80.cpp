// CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase&, CThingCreatureBase&, const CCharString&, bool) -- base
//   CCombatActionBase(owner, target, 50, CSoundPair()), three flag bytes, then the animation name
// Leaf: ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z
// Agent BEH6 (2026-12-06, run pca; NAME_FIXES_QUEUE land1123nf297): the self is the Ego_r.pdb (0x008F0D10) + FableWin.pdb spelling
//   ??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z (both creatures by reference: the second argument is a
//   CThingCreatureBase&, the `0` back-reference); was the pointer stand-in ...@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@_N@Z. The base
//   call now passes the target as the CThing& of the base constructor's PDB spelling ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@J
//   ABVCSoundPair@@@Z (Ego_r 0x00838C40 + FableWin; retail 0x00857F30, the table line witnessed by 0x00906380; engine/CCombatActionBase.h declares the
//   same constructor), a derived-to-base conversion the real hierarchy gives: engine/CThing.h + engine/CThingCreatureBase.h (the retail branches of the
//   landed 0x00986060 preamble) replace the two forward declarations, engine/CSoundPair.h and fable_string.h the local CSoundPair / CCharString models.
//   The action classes stay row-local, as at HEAD (a port onto engine/CCreatureAction_PlayCombatAnimation.h's retail branch was not probed: debt).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B7F80, length 97 bytes (+ int3 padding). Vtable 0x0127A604.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30,
// CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0.
// Shape: the zeroed sound pair's two words are written with immediates after the pushes (no free zero register here); the three
// bytes at +0x114..+0x116 are initialiser-list members stored after the vtable; the name reference is pushed before them.
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;

class CCreatureAction_PlayCombatAnimation : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual bool IsAlwaysUseAnimationMovement() const;
 public:   // vtable 0x0127A604
    bool m_flag;                            // +0x114 (descriptive: the fourth argument)
    bool m_firstFrame;                      // +0x115 (descriptive: starts true)
    bool m_started;                         // +0x116 (descriptive: starts false)
    CCreatureAction_PlayCombatAnimation(CThingCreatureBase& owner, CThingCreatureBase& target, const CCharString& animationName, bool flag);
};

CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase& owner, CThingCreatureBase& target, const CCharString& animationName, bool flag)
    : CCombatActionBase(owner, target, 50, CSoundPair())
    , m_flag(flag)
    , m_firstFrame(true)
    , m_started(false)
{
    SetCombatAnimation(animationName);
}
