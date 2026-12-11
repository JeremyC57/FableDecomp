// Leaf: ?OnCreate@CTCNamedUserActionPoints@@UAEXXZ
// Inline-budget: the retail CCharString overflow owner at 00433530 expands its three non-POD loops.
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_VECTOR_LONG_CLEAR_OWNER_PASS32
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS
#define FABLE_RETAIL_NAMED_ACTION_POINTS_CREATE_PASS32
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_VIRTUALS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECTNAMES
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCNamedUserActionPoints.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

#include "fable_assert.h"

void CTCNamedUserActionPoints::OnCreate()
{
    PThing = static_cast<CThing*>(0);
    FrameOfNextCheck = 0;
    NumberOfActionPoints = 0;
    BlockedActionPointIndexes.clear();
    FreeActionPointIndexes.clear();

    std::vector<CCharString> dummy_names;
    const NGraphicAppearance::CTCGraphicAppearance* graphic_appearance = GetParentThing().GetTCGraphicAppearance();
    graphic_appearance->GetAllDummyObjectNames(dummy_names);
    long index = 0;
    for (std::vector<CCharString>::iterator names_it = dummy_names.begin(); names_it != dummy_names.end(); ++names_it) {
        Names.push_back(*names_it);
        FreeActionPointIndexes.push_back(index);
        ++index;
        ++NumberOfActionPoints;
    }
    // Original line 40 reports an empty list in the debug builds.
    FABLE_RETAIL_ASSERT(!FreeActionPointIndexes.empty());
}
