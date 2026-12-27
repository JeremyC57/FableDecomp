// CTCRandomAppearanceMorph::~CTCRandomAppearanceMorph() -- leaves the graphic appearance of the thing, unless the thing is dead
// Leaf: ??1CTCRandomAppearanceMorph@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00727B40, 120 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCGraphicAppearance::UnregisterComponent 0x004C0000, CTCBase::~CTCBase 0x00686830.
// Class tables: 0x0126653C and 0x01266520; CAGraphicAppearanceComponent 0x0125A170.
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CONSTRUCT
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_VT_CTCRANDOMAPPEARANCEMORPH
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/CTCRandomAppearanceMorph.h"

CTCRandomAppearanceMorph::~CTCRandomAppearanceMorph()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}
