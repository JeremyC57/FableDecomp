// Leaf: ??0CCreatureAction_FireMissileTest@@QAE@AAVCThingCreatureBase@@JABVCAnimationEntry@@MJJ@Z
// CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(CThingCreatureBase*, long, CAnimationEntry*, float, long, long) -- creature action with the given animation and speed (silent sound pair), no target, remembering the missile's global index
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D5280, length 119 bytes, `ret 18h` (six arguments). Vtable 0x01285544.
// Callees: CCreatureActionBase::CCreatureActionBase(owner, float, float, CAnimationEntry*, const CSoundPair&, long, long)
//          @ 0x00693B30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem
//          @ 0x00A01B90 (CIntelligentPointer<const CThing> vtable 0x01237F1C).
// Shape: the targetless overload of 0x008D5200: eax carries argument loads, so the CSoundPair zeros become immediate
//   stores scheduled after the pushes; PTarget is built from a null pointer (`push 0` into SetPItem); GlobalIndex
//   comes from the second argument slot.
// Layout: Ego_r.pdb puts PTarget/GlobalIndex at +0xb4/+0xbc (PDB CCreatureActionBase 0xb4 bytes, retail 0xa8):
//   +0xa8/+0xb0 here; class: engine/CCreatureAction_FireMissileTest.h.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_FireMissileTest.h"
CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(CThingCreatureBase& owner, long globalIndex,
                                                                 const CAnimationEntry& animation, float speed, long c, long d)
    : CCreatureActionBase(owner, -1.0f, speed, animation, CSoundPair(), c, d)
    , PTarget(0)
    , GlobalIndex(globalIndex)
{
}
