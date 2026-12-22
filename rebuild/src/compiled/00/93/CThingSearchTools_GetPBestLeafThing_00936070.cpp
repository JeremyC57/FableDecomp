// CThingSearchTools::GetPBestLeafThing(const TFilter& filter, const TCompare& compare, TThing** out) [TFilter = CFilter_Bind2<CThingFilter_IsOnFire, CThingFilter_In2DRange>, TCompare = CThingCompare_Nearest, TThing = CThingBuilding] -- the nearest scan-visible building (type list 3) that is on fire and in 2D range
// Leaf: ??$GetPBestLeafThing@V?$CFilter_Bind2@VCThingFilter_IsOnFire@@VCThingFilter_In2DRange@@@@VCThingCompare_Nearest@@VCThingBuilding@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_IsOnFire@@VCThingFilter_In2DRange@@@@ABVCThingCompare_Nearest@@PAPAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00936070, 135 bytes (+ int3 padding to 144) (`ret 0Ch`).
// Callees: PeekTypeList 0x0049C780, the building-on-fire test 0x006A8A80, CThingFilter_In2DRange 0x006A76B0, CThingCompare_Nearest::operator()<CThingBuilding> 0x0092BE70.
// Label: the catalog calls this the <In2DRange, IsValidAttackTargetForCreature>, BestCreatureToAttack, CThingAICreature
// instance (propagated from 0x007F7040); the landed caller 0x00936210 (MinionWatchFires::IsRunnable) names it.
// Shape: the template body of the landed siblings (0x00936950 GetPBestLeafThing, GetPBestThing re-reading `*it`).
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_ISRUNNABLE
#define FABLE_RETAIL_MINIONPUTOUTFIRES_PASS27
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_GETSIGHTRADIUS
#define FABLE_RETAIL_THINGFILTERS_AND
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CAIStateGroup_MinionPutOutFires.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CThingFilter_IsOnFire.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingSearchTools.h"

template bool CThingSearchTools::GetPBestLeafThing<CFilter_Bind2<CThingFilter_IsOnFire,CThingFilter_In2DRange>,CThingCompare_Nearest,CThingBuilding>(const CFilter_Bind2<CThingFilter_IsOnFire,CThingFilter_In2DRange>&,const CThingCompare_Nearest&,CThingBuilding**) const;
