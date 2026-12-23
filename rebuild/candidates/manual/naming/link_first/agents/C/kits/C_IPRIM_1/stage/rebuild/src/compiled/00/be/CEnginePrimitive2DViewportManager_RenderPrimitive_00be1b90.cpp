// CEnginePrimitive2DViewportManager::RenderPrimitive -- a 2D viewport has nothing to draw in the 3D pass
// Leaf: ?RenderPrimitive@CEnginePrimitive2DViewportManager@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// Retail: Fable.exe @ 0x00BE1B90; slot 7 of CEnginePrimitive2DViewportManager's vftable 0x012A7ED8.
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_C2DALPHAMASKINFO_RESET_DECL
#include "engine/CEngineRenderEnums.h"
#include "engine/CEnginePrimitive2DViewportManager.h"

ERendered CEnginePrimitive2DViewportManager::RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&)
{
    return RENDERED_NOTHING;
}
