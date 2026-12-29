// CAIStateGroup_GoToPub::Listen() -- play the LISTENING animations (into, one loop, out of)
// Leaf: ?Listen@CAIStateGroup_GoToPub@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094A190, length 104 bytes (+ int3 padding).
// Callees: CCharString(const char*, long) @ 0x0099EBF0 (x3), CAIStateGroup_GoToPub::PlayAnims(.., long) @ 0x00948D40, ~CCharString @ 0x0099EAE0 (x3).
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

bool CAIStateGroup_GoToPub::Listen()
{
    return PlayAnims(CCharString("LISTENING_INTO"), CCharString("LISTENING_LOOP"),
                     CCharString("LISTENING_OUTOF"), 1l);
}
