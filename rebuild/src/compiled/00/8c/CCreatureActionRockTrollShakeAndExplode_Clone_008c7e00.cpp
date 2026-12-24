// CCreatureAction_RockTrollShakeAndExplode::Clone() const -- `return new CCreatureAction_RockTrollShakeAndExplode(*this);` with the implicit copy constructor inlined
// Leaf: ?Clone@CCreatureAction_RockTrollShakeAndExplode@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C7E00, 47 bytes: operator new(0x114) 0x00BFEA1A, null test, CCombatActionBase(const CCombatActionBase&) 0x0062F3B0,
//   the class's vftable store (0x0128154C, slot 11 is this function). The class adds no data to CCombatActionBase.
// Identity: Ego_r.pdb and FableWin.pdb ?Clone@CCreatureAction_RockTrollShakeAndExplode@@UBEPAVCCreatureActionBase@@XZ (was a non-virtual
//   ?Clone@...@@QAEPAVCCombatActionBase@@XZ on a row-local base).
// Header block: that of the landed Clone rows (0x008CF230, 0x008C02D0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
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
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"

class CCreatureAction_RockTrollShakeAndExplode : public CCombatActionBase
{
public:
    virtual void FinishAction();                    // 0x008C6CE0
    virtual void Initialise();                      // 0x008C6070
    virtual CCreatureActionBase* Clone() const;
};

CCreatureActionBase* CCreatureAction_RockTrollShakeAndExplode::Clone() const
{
    return new CCreatureAction_RockTrollShakeAndExplode(*this);
}
