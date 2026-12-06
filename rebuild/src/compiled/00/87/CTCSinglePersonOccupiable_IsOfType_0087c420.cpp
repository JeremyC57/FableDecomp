// CTCSinglePersonOccupiable::IsOfType(EOccupyType) const -- true when the parent thing's def carries the occupiable sub-def and that sub-def's
//   TypeFlags (+0x28) share a bit with the type
// Leaf: ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087C420, length 76 bytes (+4 int3), `ret 4`.
// Port (agent BEH27, 2026-12-06, the 0x007031C0 ctor unit; NAME_FIXES queued `PRIORITY beh27`): was a local model (CThing / CDefClassBase /
//   CDefPointer stand-ins and a same-TU stand-in GetSubDef body) under ?IsOfType@CTCSinglePersonOccupiable@@QAE_NK@Z; now the Ego_r + FableWin
//   spelling ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z (the only IsOfType of this class in any PDB set) on the shared headers.
//   GetSubDef<COccupiableDef> is the shared CDefClassBase_GetSubDef.h body kept out of line (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, as
//   0x0066BC10): retail's TU holds this function and that COMDAT together (0x0087C420, 0x0087C490); the visible body tells VC7.1 the callee
//   only writes through the out pointer, which gives retail's zero store after the push and the in-place `dec [ecx+4]` release. Its key is
//   COccupiableDef::StatGetTypeName() (FableWin ?StatGetTypeName@COccupiableDef@@SI?AVCCharString@@XZ, one PDB set), the requested opt-in
//   FABLE_RETAIL_COCCUPIABLEDEF_STATGETTYPENAME (HEADER_REQUESTS: COccupiableDef.h is agent DEF's).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_COCCUPIABLEDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_COCCUPIABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOFTYPE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefPointer.h"
#include "engine/COccupiableDef.h"
#include "engine/CTCSinglePersonOccupiable.h"
#include "engine/CDefClassBase_GetSubDef.h"

bool CTCSinglePersonOccupiable::IsOfType(EOccupyType type) const
{
    CDefPointer<const COccupiableDef> def;
    if (GetParentThing().PeekBaseDef().GetSubDef(&def) && (def->TypeFlags & type))
        return true;
    return false;
}

