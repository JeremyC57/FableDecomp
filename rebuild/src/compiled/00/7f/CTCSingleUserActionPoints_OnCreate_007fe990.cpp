#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
// Leaf: ?OnCreate@CTCSingleUserActionPoints@@UAEXXZ
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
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
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "stlport/fable_algorithm.h"

extern const CCharString ACTION_POINT;

void CTCSingleUserActionPoints::OnCreate()
{
    PThing = static_cast<CThing*>(0);
    FrameOfNextCheck = 0;
    NumberOfActionPoints = 0;
    BlockedActionPointIndexes.clear();
    FreeActionPointIndexes.clear();
    std::vector<CCharString> dummy_names;
    NGraphicAppearance::CTCGraphicAppearance* graphic_appearance = GetParentThing().GetTCGraphicAppearance();
    graphic_appearance->GetAllDummyObjectNames(dummy_names);
    long index = 0;
    std::vector<CCharString>::iterator names_it = dummy_names.begin();
    while ((names_it = std::find(names_it, dummy_names.end(), ACTION_POINT)) != dummy_names.end()) {
        FreeActionPointIndexes.push_back(index);
        ++index;
        ++names_it;
        ++NumberOfActionPoints;
    }
}