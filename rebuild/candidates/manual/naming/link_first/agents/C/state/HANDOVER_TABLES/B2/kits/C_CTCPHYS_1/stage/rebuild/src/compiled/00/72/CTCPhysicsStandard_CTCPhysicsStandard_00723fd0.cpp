// CTCPhysicsStandard::CTCPhysicsStandard(CThing& owner) -- CTCPhysicsBase(owner), no physics mesh info, RHSetLastFrameSet 0, all flags clear except FeelsGravity and PhysicsEnabled
// Leaf: ??0CTCPhysicsStandard@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00723FD0, 50 bytes; stores the class table 0x01265F84. Callee: CTCPhysicsBase::CTCPhysicsBase(CThing&) 0x006B0730.
// Shape: every bit field of both bytes is initialised, so VC7.1 folds each byte's eight stores into one (`mov al,4` for both).
// TU: the destructor 0x00723F90 stands in front of this constructor in Fable.exe. With both in one file the deleting destructor 0x00724DE0 beside the class table
//   0x01265F84 takes the destructor in line (78 bytes), as Fable.exe has it.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_OVERRIDES
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_SETPHYSICSMESHBANKINDEX
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_VSLOTS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLUSHNORMAL_PASS26
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLUSHONGROUND
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_UPDATEINTERPOLATION
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE_OVERRIDE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_WHOLE_TABLE
#include "engine/CTCPhysicsStandard.h"
#include "engine/CThingPhysicsMeshInfo.h"

CTCPhysicsStandard::~CTCPhysicsStandard()
{
    if (PPhysicsMeshInfo)
        delete PPhysicsMeshInfo;
}

CTCPhysicsStandard::CTCPhysicsStandard(CThing& owner)
    : CTCPhysicsBase(owner), PPhysicsMeshInfo(0), RHSetLastFrameSet(0),
      AlwaysFacingMovementDirection(false), AngledWithGround(false), FeelsGravity(true), FeelsAirResistance(false),
      OnGround(false), OnMesh(false), InteractsWithThings(false), CollidesWithThings(false),
      CollidesWithThingsOneWay(false), CollidesWithLandscape(false), PhysicsEnabled(true), Immoveable(false),
      NavigationLayers(false), PushableByHero(false), ExcludingCreatures(false), Impassable(false)
{
}
