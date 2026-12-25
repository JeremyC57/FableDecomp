// CTCQuestCard::CTCQuestCard(CThing& thing) -- CTCBase(thing), null quest-card def, flags cleared, FeatIndex -1, five empty strings, then the def is fetched from the thing's def and the gold/renown rewards copied
// Leaf: ??0CTCQuestCard@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007026A0, 114 bytes, thiscall, `ret 4`, returns this.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, CCharString::CCharString() 0x0099E4B0 (x5), CDefClassBase::GetSubDef<CQuestCardDef> 0x00702930.
// Class: engine/CTCQuestCard.h (PDB layout = retail), so the class table 0x01264C44 this file writes has all 28 slots of Fable.exe.
// Shape: GetSubDef writes straight into the PDef member; the rewards are read back through PDef.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCQUESTCARD
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CQuestCardDef.h"
#include "engine/CTCQuestCard.h"

CTCQuestCard::CTCQuestCard(CThing& thing)
    : CTCBase(thing)
    , Finished(false)
    , Replayable(false)
    , FeatIndex(-1)
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    GoldReward = PDef->GoldReward;
    RenownReward = PDef->RenownReward;
}
