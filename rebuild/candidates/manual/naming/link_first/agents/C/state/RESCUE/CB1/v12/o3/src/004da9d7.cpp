// CTCActionUseReadable::CTCActionUseReadable(CThing&) -- the component of a thing
// Leaf: ??0CTCActionUseReadable@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DA9D7, 36 bytes, `ret 4`, compiled for size. Class table: 0x0123F234 (RTTI .?AVCTCActionUseReadable@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCActionUseBase::CTCActionUseBase 0x004DA939. The deleting destructor is the compiler's own; its row is this source.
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
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCActionUseReadable.h"

CTCActionUseReadable::CTCActionUseReadable(CThing& thing)
    : CTCActionUseBase(thing)
{
}
