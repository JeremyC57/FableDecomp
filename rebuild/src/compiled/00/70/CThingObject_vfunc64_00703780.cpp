// CThingObject::IsCover() const -- true when the thing has a single-person-occupiable component whose occupiable def is of the cover type
// Leaf: ?IsCover@CThingObject@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00703780, length 69 bytes (+11 int3). ??_7CThingObject 0x01264DCC slot 64.
// Port (agent BEH27, 2026-12-06, the 0x007031C0 ctor unit): was a local model under the stand-in self ?vfunc_64@CThingObject@@UAE_NXZ that
//   called 0x0087C420 as the made-up ?HasProperty@CTCBase@@QAE_NK@Z; now the Ego_r + FableWin public const virtual ?IsCover@CThingObject@@UBE_NXZ
//   (FABLE_RETAIL_CTHINGOBJECT_VSLOTS2) on the shared headers: PeekTC<const CTCSinglePersonOccupiable> (the UsingComponents test `test ah,10h`
//   on +0x34 = bit 172 TCI_SINGLE_PERSON_OCCUPIABLE, const LowerBound 0x004365B0) and ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z
//   0x0087C420 with OCCUPY_TYPE_COVER (= 1, Ego_r.pdb LF_ENUM EOccupyType; `push 1`), respelt in this run.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CTHINGOBJECT_DEFINITION
#define FABLE_RETAIL_CTHINGOBJECT_VSLOTS2
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOCCUPIED
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOFTYPE
#include "fable_string.h"
#include "engine/CThingObject.h"
#include "engine/CTCSinglePersonOccupiable.h"

bool CThingObject::IsCover() const
{
    const CTCSinglePersonOccupiable* tc;
    if (PeekTC(&tc))
        return tc->IsOfType(OCCUPY_TYPE_COVER);
    return false;
}
