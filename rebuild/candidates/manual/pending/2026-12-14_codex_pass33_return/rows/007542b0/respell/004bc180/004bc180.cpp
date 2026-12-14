// Flags: /O2 /Oy /W3
// Leaf: ?GetFadeDistance@CTCGraphicAppearance@NGraphicAppearance@@QBEMXZ
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CThingBaseDef.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
namespace NGlobalConsole {
    extern bool ForcePrimitiveFadeDistance;
    extern long PrimitiveFadeDistance;
}
float NGraphicAppearance::CTCGraphicAppearance::GetFadeDistance() const
{
    if (NGlobalConsole::ForcePrimitiveFadeDistance)
        return static_cast<float>(NGlobalConsole::PrimitiveFadeDistance);
    return GetParentThing().PeekBaseDef().RenderFadeDistance;
}
