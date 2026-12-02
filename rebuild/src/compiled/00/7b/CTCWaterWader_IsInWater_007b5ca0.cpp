// Original tc_water_wader.obj shares this private query with FrameUpdate.
// Leaf: ?IsInWater@CTCWaterWader@@ABEXAA_N0AAM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWATERWADER_ISINWATER_PASS30
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_WASRENDERED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_PASS22_WATERHEIGHT
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD

#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorldMap.h"
#include "engine/CTCWaterWader.h"


namespace {
// Fidelity: scaffolding, not retail. Explicit instantiation can name private members.
typedef void (CTCWaterWader::*WaterQuery)(bool&, bool&, float&) const;
template<WaterQuery Member> WaterQuery ReferenceWaterQuery() {
    return Member;
}
template WaterQuery ReferenceWaterQuery<&CTCWaterWader::IsInWater>();
}
