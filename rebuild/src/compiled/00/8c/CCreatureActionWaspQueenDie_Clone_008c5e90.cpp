// CCreatureAction_WaspQueenDie::Clone() const -- a heap copy of this action (the implicit copy constructor inlined: the
//   CCombatActionBase copy constructor, this class's vftable, LoopNum)
// Leaf: ?Clone@CCreatureAction_WaspQueenDie@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C5E90, 59 bytes: operator new(0x118), ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0,
//   vftable 0x01280D84 (RTTI CCreatureAction_WaspQueenDie), the dword at +0x114 copied.
// Name: Ego_r.pdb + FableWin.pdb ?Clone@CCreatureAction_WaspQueenDie@@UBEPAVCCreatureActionBase@@XZ (slot 11 of the WaspQueenDie vftable).
// Port + respell (agent BEH37 uWC): was the generated stand-in ?Clone@CCreatureAction_WaspQueenDie@@QAEPAUCBase_0062f3b0@@XZ on a padded
//   base; now the shared CCombatActionBase.h / CCreatureActionBase.h (the landed 0x008C52C0 preamble) with CCreatureAction_WaspQueenDie
//   declared in the row as the landed 0x008C52C0 / 0x008C5370 declare it (no shared header; Ego_r LoopNum +0x12C, retail +0x114).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"

class CCreatureAction_WaspQueenDie : public CCombatActionBase {        // retail sizeof 0x118, vtable 0x01280D84 (no shared header)
public:
    CCreatureAction_WaspQueenDie(CThingCreatureBase& creature, long loop_num)   // FableWin.pdb inline ctor
        : CCombatActionBase(creature, 250, CSoundPair())
        , LoopNum(loop_num)
    {
    }
    virtual void FrameUpdate();                                          // 0x008C3F20
    virtual void Initialise();                                           // 0x008C3E50
    virtual CCreatureActionBase* Clone() const;                          // 0x008C5E90
    virtual bool HasFrameUpdate() const;                                 // 0x008C5B70
    virtual void FinishAction();                                         // 0x008C5370
protected:
    long LoopNum;                                                        // +0x114 (Ego_r.pdb +0x12c)
};

CCreatureActionBase* CCreatureAction_WaspQueenDie::Clone() const
{
    return new CCreatureAction_WaspQueenDie(*this);
}
