// CTCActionUseReadable::IsComponentSerialisable() const -- the component is saved
// Leaf: ?IsComponentSerialisable@CTCActionUseReadable@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DAA0B, 3 bytes, slot 23 of the class table 0x0123F234.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
#define FABLE_RETAIL_CTCACTIONUSEREADABLE_PASS24
#define FABLE_RETAIL_CTCACTIONUSEREADABLE_ONCREATE
#define FABLE_RETAIL_CTCACTIONUSEREADABLE_LIFETIME
#define FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCActionUseReadable.h"
#pragma optimize("s", on)

bool CTCActionUseReadable::IsComponentSerialisable() const
{
    return true;
}
