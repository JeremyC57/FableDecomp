// CNearestBuildingWithProperty::operator()(const CIntelligentPointer<CThingBuilding>&) -- building search functor: a building whose sim definition has the wanted property bit and lies nearer (squared distance) than the best so far becomes the nearest
// Leaf: ??RCNearestBuildingWithProperty@@QAEXABV?$CIntelligentPointer@VCThingBuilding@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F056, 164 bytes (`ret 4`). Size-optimised TU with a frame pointer: `#pragma optimize("y",
//   off)` + `#pragma optimize("s", on)` (GOTCHAS: a frame-pointer body ending in `leave` that still uses esi freely).
// Callees: CBaseIntelligentPointer::GetPItem() 0x00A01B50 (three times), CThingBuilding::PeekPSimDefinition() 0x0082D2D0
//   (CDefPointer returned through the hidden pointer; GOTCHAS: not PeekPMaterial), CThing::GetPos() 0x004C73D0; the def's
//   virtual slot 1 (+4) when the temporary pointer drops the last reference.
// Layout = Ego_r.pdb CNearestBuildingWithProperty (24 bytes): BuildingProperty +0 (ESimBuildingProperty bit mask), Pos +4,
//   NearestBuilding +0x10, BestDistanceSquared +0x14; the sim def's property bits at +0x3c, its reference count at +4.
// Classes: the shared headers.
// Shape: the def pointer is a scoped CDefPointer local (inline release at the end, skipped when null); the squared distance
//   is a named float (`fst` into the frame) compared only when a building is already held (`test ah,5 ; jp`: strictly nearer).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingBuilding.h"
#include "engine/CNearestBuildingWithProperty.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

void CNearestBuildingWithProperty::operator()(const CIntelligentPointer<CThingBuilding>& thing)
{
    CDefPointer<const CSimBuildingDef> def = thing->PeekPSimDefinition();
    if (def.Get()) {
        if (def->Property & BuildingProperty) {
            float distanceSquared = (thing->GetPos() - Pos).GetSquaredMagnitude();
            if (NearestBuilding == 0 || distanceSquared < BestDistanceSquared) {
                NearestBuilding = thing.Get();
                BestDistanceSquared = distanceSquared;
            }
        }
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("t", on)   // the unused copies of 0x0050C060 and 0x0050F890 at the end of the unit are speed code, as their homes
#endif
