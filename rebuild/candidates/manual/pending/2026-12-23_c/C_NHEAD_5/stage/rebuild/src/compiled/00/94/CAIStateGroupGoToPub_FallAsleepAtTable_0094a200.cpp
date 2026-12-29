// CAIStateGroup_GoToPub::SlumpDrunk() -- play the SLUMPED_DRUNK_AT_TABLE animations (into, loop, out of) for a random whole number of seconds from 0 to 9
// Leaf: ?SlumpDrunk@CAIStateGroup_GoToPub@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094A200, length 165 bytes (+ int3 padding).
// Callees: as FallAsleep 0x0094A0E0.
// Name: protected member (IAE) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the function of this name in
// FableWin.exe (0x02BC03A0) and ego_r.exe (0x0096DA80) uses the same three SLUMPED_DRUNK_AT_TABLE strings.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_PLAYANIMS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/GFRandom.h"

bool CAIStateGroup_GoToPub::SlumpDrunk()
{
    float seconds = (float)GFRandom(10, GetPWorldSeed());
    return PlayAnims(CCharString("SLUMPED_DRUNK_AT_TABLE_INTO"), CCharString("SLUMPED_DRUNK_AT_TABLE_LOOP"),
                     CCharString("SLUMPED_DRUNK_AT_TABLE_OUTOF"), seconds);
}
