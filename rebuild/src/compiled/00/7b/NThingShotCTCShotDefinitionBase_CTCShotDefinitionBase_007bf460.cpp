// NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase(CThing& thing) -- CTCBase's constructor, then the class's own table and the members: no things, no
//   definitions, initial velocity -1
// Leaf: ??0CTCShotDefinitionBase@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x007BF460, 172 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CTCBase::CTCBase 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, CBaseIntelligentPointer::SetPItem 0x00A01B90.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"

NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase(CThing& thing)
    : CTCBase(thing), SubShotsTriggered(false), MadeSound(false), CanBeDeflected(true), InitialVelocity(-1.0f),
      PBestCollisionThing(0), BestCollisionType(COLLIDE_TYPE_NONE), PBestCollisionHitLocation(0), MultiArrowShotType(false)
{
}
