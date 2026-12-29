// CAIStateGroup_GoToPub::TellStory() -- play the TELLING_STORY animations (into, loop, out of) for a random whole number of seconds from 0 to 9; the table knows meanwhile that someone talks
// Leaf: ?TellStory@CAIStateGroup_GoToPub@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094A2B0, length 241 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PTable +0x24), CVectorMap::LowerBound @ 0x0040F020 (GetTC expanded, TCI_TAVERN_TABLE),
// CAIStateGroupBase::GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890 (GFRandom expanded), CCharString(const char*, long) @ 0x0099EBF0 (x3),
// CAIStateGroup_GoToPub::PlayAnims(.., float) @ 0x00948EF0, ~CCharString @ 0x0099EAE0 (x3).
// Name: protected member (IAE) in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Shape: `table` has no start value; a table without the component leaves it unset, as in Fable.exe.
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
#define FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CTCTavernTable.h"
#include "engine/GFRandom.h"

bool CAIStateGroup_GoToPub::TellStory()
{
    CTCTavernTable* table;
    PTable.Get()->GetTC(TCI_TAVERN_TABLE, &table);
    table->SomeoneTalking = true;
    float seconds = (float)GFRandom(10, GetPWorldSeed());
    bool result = PlayAnims(CCharString("TELLING_STORY_INTO"), CCharString("TELLING_STORY_LOOP"),
                            CCharString("TELLING_STORY_OUTOF"), seconds);
    table->SomeoneTalking = false;
    return result;
}
