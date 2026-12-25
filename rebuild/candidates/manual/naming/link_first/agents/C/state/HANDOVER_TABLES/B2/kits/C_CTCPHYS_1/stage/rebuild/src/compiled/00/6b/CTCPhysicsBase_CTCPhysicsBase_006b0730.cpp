// CTCPhysicsBase::CTCPhysicsBase(CThing&) -- base constructor, then zero position / old position / velocity, Radius = -1, null definition pointer, clear the two moving bits
// Leaf: ??0CTCPhysicsBase@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B0730; stores the class table 0x0125D2C4. Callee: CTCBase::CTCBase(CThing&) 0x00686800.
// TU: the class is that of engine/CTCPhysicsBase.h with every virtual function. Its destructor is the compiler's own (both PDBs), so VC7.1 writes 0x006B14F0 and the
//   deleting destructor 0x006B14D0 beside the class table of this file.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#include "engine/CTCPhysicsBase.h"

CTCPhysicsBase::CTCPhysicsBase(CThing& thing)
    : CTCBase(thing),
      Position(0.0f, 0.0f, 0.0f),
      OldPosition(0.0f, 0.0f, 0.0f),
      OldPositionLastFrameSet(0),
      Velocity(0.0f, 0.0f, 0.0f),
      Radius(-1.0f)
{
    Moving = false;
    OldMoving = false;
}
