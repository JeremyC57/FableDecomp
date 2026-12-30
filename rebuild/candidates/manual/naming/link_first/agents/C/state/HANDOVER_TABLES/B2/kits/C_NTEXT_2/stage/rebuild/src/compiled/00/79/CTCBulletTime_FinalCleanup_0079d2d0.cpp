// CTCBulletTime::FinalCleanup() -- ends the slow time: the hero moves at his own speed again and what he carries is filtered again
// Leaf: ?FinalCleanup@CTCBulletTime@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079D2D0.
// Callees: the LowerBound of the interface map 0x0040F020 (GetTC is expanded), the erase of the multiplier map 0x0058119B and
//   CTCHaste::UpdateActionSpeedMultiplier 0x00800020 (UnsetActionSpeedMultiplier is expanded).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_CTCHASTE
#define FABLE_RETAIL_CTCHASTE_UNSET_INLINE
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCBULLETTIME_MEMBERS
#define FABLE_RETAIL_CTCBULLETTIME_VSLOTS2
#define FABLE_RETAIL_CTCCARRYING_BYPASSFILTERS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_map.h"
#include "engine/CTCHaste.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCBulletTime.h"

void CTCBulletTime::FinalCleanup()
{
    Pausable = false;
    CTCHaste* haste;
    if (ParentThing->GetTC(TCI_HASTE, &haste))
        haste->UnsetActionSpeedMultiplier(this);
    CTCCarrying* carrying;
    if (ParentThing->GetTC(TCI_CARRYING, &carrying))
        carrying->BypassFilters = false;
}
