// CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell() -- CCombatActionBase(150), Level and DrainDefIndex zero, then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BBB10, length 48 bytes.
// Callees: 0x00857E40 CCombatActionBase::CCombatActionBase(long)
// The class table stored is CCreatureAction_CastWillDrainLifeSpell's (0x012645EC); its RTTI base is CCombatActionBase itself, so the
// two zero stores at +0x114/+0x118 (PDB: Level, DrainDefIndex) are this constructor's own member initialisers.
// Base constructor 0x00857E40: ??0CCombatActionBase@@IAE@J@Z (Ego_r.pdb, FableWin.pdb), protected. The class is completed in
//   place (no shared header yet): the same prelude as the class's Clone row 0x006F8280, so the class table is the full one.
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
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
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

class CCreatureActionBase;
class CCreatureAction_CastWillDrainLifeSpell : public CCombatActionBase
{
public:
    CCreatureAction_CastWillDrainLifeSpell();
    virtual void PerformAction();                                     // slot 3 ?PerformAction@CCreatureAction_CastWillDrainLifeSpell@@UAEXXZ (egor+fablewin)
    virtual CCreatureActionBase* Clone() const;                       // slot 11 ?Clone@CCreatureAction_CastWillDrainLifeSpell@@UBEPAVCCreatureActionBase@@XZ (egor+fablewin)
    virtual void Initialise();                                        // slot 12 ?Initialise@CCreatureAction_CastWillDrainLifeSpell@@UAEXXZ (egor+fablewin)
public:
    long Level;                               // +0x114 (Ego_r.pdb long Level at +0x12C)
    long DrainDefIndex;                       // +0x118 (Ego_r.pdb long DrainDefIndex at +0x130)
};

CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell()
    : CCombatActionBase(150)
    , Level(0)
    , DrainDefIndex(0)
{
}
