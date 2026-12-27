// CTCVillageMember::CTCVillageMember(CThing&) -- the component of a thing: it belongs to no village
// Leaf: ??0CTCVillageMember@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DAEE9, 46 bytes, `ret 4`, compiled for size. Class table: 0x0124007C (RTTI .?AVCTCVillageMember@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCBase::CTCBase 0x00686800. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCVILLAGEMEMBER_LIFETIME
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // called: 0x004A96F0
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "engine/CVillageMemberDef.h"
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCVillageMember.h"

CTCVillageMember::CTCVillageMember(CThing& thing)
    : CTCBase(thing)
    , PVillage(0)
    , VillageUID(0)
{
}
