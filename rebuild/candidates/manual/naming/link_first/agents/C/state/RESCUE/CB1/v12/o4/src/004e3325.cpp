// CTCNymph::CTCNymph(CThing&) -- the component of a thing: no effects, no target
// Leaf: ??0CTCNymph@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3325, 97 bytes, `ret 4`, compiled for size. Class table: 0x01242AD4 (RTTI .?AVCTCNymph@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCBase::CTCBase 0x00686800. The deleting destructor is the compiler's own; its row is this source.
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
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCNymph.h"

CTCNymph::CTCNymph(CThing& thing)
    : CTCBase(thing)
{
}
