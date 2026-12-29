// CAIStateGroup_NonVillageGuardPatrol::Cleanup() -- clear CurrentGuardpostThing: `CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(0)` through a converting frame temporary
// Leaf: ?Cleanup@CAIStateGroup_NonVillageGuardPatrol@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093CA60, 66 bytes, thiscall, plain `ret`.
// Identity (proven): vtable 0x0128B87C (RTTI .?AVCAIStateGroup_NonVillageGuardPatrol@@) slot 9 = Cleanup; PDB ?Cleanup@CAIStateGroup_NonVillageGuardPatrol@@UAEXXZ; member CurrentGuardpostThing (CIntelligentPointer<const CThingTrackNode>, vtable 0x0125A894) at +0x14.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90 (twice), GetPItem 0x00A01B50,
//   ~CBaseIntelligentPointer 0x00A01C10; the temporary's CIntelligentPointer<const CThingTrackNode> vtable 0x0125A894.
// Shape (family K015, representative 0x006E8B10): the inline converting constructor (base ctor, vtable store, SetPItem(0)),
//   the inline operator= `SetPItem(other.GetPItem())` into the member, then the base destructor called directly (the
//   derived destructor is implicit) -- the landed CAIStateGroup_EnemyCreatureBase::Cleanup 0x0091D850 / CCombatRing::Reset
//   0x006E8B60 form.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_ALLOC_UNIT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CThingTrackNode.h"
#include "engine/CAIStateGroup_NonVillageGuardPatrol.h"

void CAIStateGroup_NonVillageGuardPatrol::Cleanup()
{
    CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(0);
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
