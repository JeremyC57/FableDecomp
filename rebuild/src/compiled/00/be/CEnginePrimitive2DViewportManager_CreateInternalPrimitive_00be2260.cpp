// CEnginePrimitive2DViewportManager::CreateInternalPrimitive(EEnginePrimitiveType type) -- make the 2D viewport's internal primitive (0xA0 bytes)
// Leaf: ?CreateInternalPrimitive@CEnginePrimitive2DViewportManager@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Retail: Fable.exe @ 0x00BE2260; slot 1 of CEnginePrimitive2DViewportManager's vftable 0x012A7ED8.
// Callees: operator new; the constructor 0x00BE21F0.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DVIEWPORT_CTOR
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_C2DALPHAMASKINFO_RESET_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#include "engine/CEngineInternalPrimitive2DViewport.h"
#include "engine/CEnginePrimitive2DViewportManager.h"

CEngineInternalPrimitiveBase* CEnginePrimitive2DViewportManager::CreateInternalPrimitive(EEnginePrimitiveType)
{
    return new CEngineInternalPrimitive2DViewport;
}
