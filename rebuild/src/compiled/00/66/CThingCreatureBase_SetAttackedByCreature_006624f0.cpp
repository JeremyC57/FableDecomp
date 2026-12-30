// CThingCreatureBase::SetAttackedByCreature(CThingCreatureBase* attacker) -- record the attacker and the world frame of the attack
// Leaf: ?SetAttackedByCreature@CThingCreatureBase@@QAEXPAV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006624F0, 85 bytes (+ int3 padding).
// Callees: static CWorld::GetWorldFrame @ 0x0049D870, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10,
//          SetPItem @ 0x00A01B90 (on the temporary, then on PLastAttackedByCreature), GetPItem @ 0x00A01B50,
//          ~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x0123E7D8: CIntelligentPointer<CThingCreatureBase> (the
//          inlined derived constructor's store).
// Layout: PLastAttackedByCreature at retail +0xf4, WFLastAttackedByCreature at +0xfc (PDB +0x110/+0x118).
// Shape: `PLastAttackedByCreature = attacker;` (the frame store comes first).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETATTACKEDBYCREATURE
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code

void CThingCreatureBase::SetAttackedByCreature(CThingCreatureBase* attacker)
{
    WFLastAttackedByCreature = CWorld::GetFrame();
    PLastAttackedByCreature = attacker;
}
