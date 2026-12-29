// CAIStateGroup_GoToPub::FallAsleep() -- play the FALLING_ASLEEP animations (into, loop, out of) for a random whole number of seconds from 0 to 19
// Leaf: ?FallAsleep@CAIStateGroup_GoToPub@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094A0E0, length 165 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890 (GFRandom expanded), CCharString(const char*, long) @ 0x0099EBF0 (x3),
// CAIStateGroup_GoToPub::PlayAnims(.., float) @ 0x00948EF0, ~CCharString @ 0x0099EAE0 (x3).
// Name: protected member (IAE) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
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

bool CAIStateGroup_GoToPub::FallAsleep()
{
    float seconds = (float)GFRandom(20, GetPWorldSeed());
    return PlayAnims(CCharString("FALLING_ASLEEP_INTO"), CCharString("FALLING_ASLEEP_LOOP"),
                     CCharString("FALLING_ASLEEP_OUTOF"), seconds);
}
