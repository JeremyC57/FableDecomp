// CTCTargetingSpirit::CTCTargetingSpirit(CThing& thing) -- the targeting base, then the empty vector of targets
// Leaf: ??0CTCTargetingSpirit@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DEBD4, 35 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x012419A4 (retail RTTI .?AVCTCTargetingSpirit@@).
// Calls: CTCTargetingBase::CTCTargetingBase(CThing&) 0x007F58E0.
// Shape: compiled for size; MaxTargetingDistance +0x38 and TargetedPos +0x48 are not set here.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTCTARGETINGBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE           // ~vector 0x004406D0 stays a call in the deleting destructor
#define FABLE_RETAIL_VT_CTCTARGETINGSPIRIT
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CTCTargetingSpirit.h"
#pragma optimize("s", on)

CTCTargetingSpirit::CTCTargetingSpirit(CThing& thing)
    : CTCTargetingBase(thing)
{
}
