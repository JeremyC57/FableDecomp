// CCreatureAction_WaspQueenDie::CCreatureAction_WaspQueenDie(CThingCreatureBase&, long)
// Leaf: ??0CCreatureAction_WaspQueenDie@@QAE@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C5B30. FableWin.pdb has the name (one PDB) and takes the function from combat_action_scorpion.obj, right behind
//   its first user CCreatureAction_WaspQueenDeath::FinishAction: an inline constructor of the class. The unnamed-namespace helper creates an object, so
//   the compiler writes the constructor (the helper is internal, no address).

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

namespace {
CCreatureActionBase* CreateWaspQueenDie(CThingCreatureBase& creature, long loop_num)
{
    return new CCreatureAction_WaspQueenDie(creature, loop_num);
}
}
