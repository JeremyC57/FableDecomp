// CThingFilter_IsPreferredFirePoint::operator()(const CThing& thing) const -- the thing is a single-person occupiable whose definition
// is of occupy type OCCUPY_TYPE_PREFERRED_FIRE_POINT (4)
// Leaf: ??RCThingFilter_IsPreferredFirePoint@@QBE_NABVCThing@@@Z
// Name (agent BEH28, 2026-12-06): Ego_r.pdb 0x005A4970 + FableWin.pdb 0x01F959D0 ??RCThingFilter_IsPreferredFirePoint@@QBE_NABVCThing@@@Z (the
//   binder 0x0095DB90 GetAllThingsInRoughArea<.., CFilter_Bind2<CThingFilter_IsPreferredFirePoint, ..> > already binds this spelling; in
//   both PDBs it follows ??RCThingFilter_IsMySleepPoint (Ego_r 0x005A48A0), as retail 0x006A89E0 follows 0x006A8930). Was the made-up
//   CThingFilter_IsOccupiableOfType (no PDB set has it). Ego_r layout: CThingFilter_IsPreferredFirePoint, 1 byte, no members
//   (engine/CThingFirePointFilters.h, the class the binder 0x0095DB90 uses).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A89E0, length 80 bytes (+ int3 padding), `ret 4`, `this` unused.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (PeekTC<const CTCSinglePersonOccupiable>, key 0xAC),
//   ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z @ 0x0087C420 (Ego_r + FableWin, `push 4`).
// Port (agent BEH28): the local CThing / CTCMap / CTCSinglePersonOccupiable models replaced by the shared headers (CThing.h
//   GETTC_EXPANDED PeekTC<T>, CTCSinglePersonOccupiable.h _ISOCCUPIED StatGetInterfaceType + _ISOFTYPE IsOfType(EOccupyType) const).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF   // std::unary_negate, which engine/CThingFirePointFilters.h names (as the binder 0x0095DB90)
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOCCUPIED
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOFTYPE
#include "engine/CThing.h"
#include "engine/CTCSinglePersonOccupiable.h"
#include "engine/CThingFirePointFilters.h"

bool CThingFilter_IsPreferredFirePoint::operator()(const CThing& thing) const
{
    const CTCSinglePersonOccupiable* occupiable;
    if (thing.PeekTC(&occupiable) && occupiable->IsOfType(OCCUPY_TYPE_PREFERRED_FIRE_POINT))
        return true;
    return false;
}
