// CThingHolySite::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- the preparation of the base class, then the graphic appearance
// Leaf: ?DrawPreparePrimitivesForRendering@CThingHolySite@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0083BA70, 41 bytes.
// Slot 36 of the class table 0x012452DC. Callees: CThingPhysical::DrawPreparePrimitivesForRendering 0x006A64D0,
// NGraphicAppearance::CTCGraphicAppearance::Draw 0x004BE4E0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGHOLYSITE_OVERRIDES
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DRAW
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CThingHolySite.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

bool CThingHolySite::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (CThingPhysical::DrawPreparePrimitivesForRendering(info)) {
        PTCGraphicAppearance->Draw(info);
        return true;
    }
    return false;
}
