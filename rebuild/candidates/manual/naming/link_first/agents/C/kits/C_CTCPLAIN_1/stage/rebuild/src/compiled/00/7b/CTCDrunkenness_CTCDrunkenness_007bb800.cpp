// CTCDrunkenness::CTCDrunkenness(CThing& thing) -- sober, the seconds of a frame, and a drunkenness threshold of the thing's own: 0.5 to 1.5 times that of the definition
// Leaf: ??0CTCDrunkenness@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BB800, 147 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, GetSubDef<CDrunkennessDef> 0x007BB920, CTCBase::GetPWorldSeed 0x00686DA0, GFFloatRandom 0x004978A0.
// Class table: 0x0126DEB4.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDRUNKENNESSDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_VT_CTCDRUNKENNESS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDrunkennessDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFFloatRandom.h"
#include "engine/CTCDrunkenness.h"

CTCDrunkenness::CTCDrunkenness(CThing& thing)
    : CTCBase(thing), FrameLastUpdatedSobering(0), SecondsPerFrame(1.0f / CMainGameComponent::GetConstantFPS())
{
    CDefPointer<const CDrunkennessDef> def;
    ParentThing->GetPBaseDef()->GetSubDef(&def);
    float factor = GFFloatRandom(1.0f, GetPWorldSeed()) + 0.5f;
    ThisDrunkennessThreshold = factor * def->DrunkennessThresholdMult;
}
