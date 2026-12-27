// CTCNymph::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCNymph@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E338C, 16 bytes, `ret 4`, slot 22 of the class table 0x01242AD4. Callee: StatGetClassTypeName 0x004D617B.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CTCNYMPH_LIFETIME
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCNymph.h"
#pragma optimize("s", on)

CCharString CTCNymph::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
