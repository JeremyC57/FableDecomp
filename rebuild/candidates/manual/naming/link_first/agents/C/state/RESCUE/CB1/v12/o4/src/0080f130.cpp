// CTCNymph::GetRandomFlightHeight() -- a height between the two of the definition, in 1000 steps
// Leaf: ?GetRandomFlightHeight@CTCNymph@@IAEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080F130, 93 bytes. GFRandom is expanded.
// Callees: CTCBase::GetWorld 0x00686A70, CWorld::GetWorldSeed 0x0049D810, GFROR13 0x00497890.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS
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
#include "engine/CWorld.h"
#include "engine/GFRandom.h"

float CTCNymph::GetRandomFlightHeight()
{
    unsigned long* seed = GetWorld().GetWorldSeed();
    unsigned long random = GFRandom(1000, seed);
    float step = (PDef->MaxHeight - PDef->MinHeight) * 0.001f;
    return step * (float)random + PDef->MinHeight;
}
