// Flags: /O2 /Oy /W3
// Leaf: ?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_LIGHTINGCHANNEL
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_GRAPHIC_APPEARANCE_DIRTY_PASS33
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ORIGINAL_CURSOR_HELPERS
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
void NGraphicAppearance::CTCGraphicAppearance::SetAsChanged(unsigned long reasons)
{
    
    GetParentThing().AddToRenderList();
    if ((reasons & 8) && !(UpdatePrimitiveReasons & 8) && !Primitives.empty())
        ClearAllPrimitives();
    UpdatePrimitiveReasons |= reasons;
}
