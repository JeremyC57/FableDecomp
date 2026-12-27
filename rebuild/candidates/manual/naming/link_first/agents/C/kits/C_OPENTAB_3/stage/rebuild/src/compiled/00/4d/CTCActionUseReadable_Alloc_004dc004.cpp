// CTCActionUseReadable::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCActionUseReadable@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DC004, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x004DA9D7.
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

CTCBase* FABLE_FASTCALL CTCActionUseReadable::Alloc(CThing& thing)
{
    return new CTCActionUseReadable(thing);
}
