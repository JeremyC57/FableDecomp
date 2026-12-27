// CTCCarryable::CTCCarryable(CThing& thing) -- carried by nothing
// Leaf: ??0CTCCarryable@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D3D0E, 52 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x0123B35C (retail RTTI .?AVCTCCarryable@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYABLE_VSLOTS3
#define FABLE_RETAIL_CARRYABLE_POSE_PASS29
#define FABLE_RETAIL_VT_CTCCARRYABLE
#pragma optimize("s", on)
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCCarryable.h"

CTCCarryable::CTCCarryable(CThing& thing)
    : CTCBase(thing)
    , ForceFragility(false)
    , PCarryingTC(0)
    , OffsetCoordRelativeToAttachToDummy(0.0f, 0.0f, 0.0f)
    , OffsetAmount(0.0f)
{
}
