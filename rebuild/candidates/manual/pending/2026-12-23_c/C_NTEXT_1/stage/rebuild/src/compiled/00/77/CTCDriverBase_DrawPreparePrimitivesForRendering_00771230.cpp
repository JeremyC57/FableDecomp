// CTCDriverBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- draws the graphic appearance of the thing, if it has one
// Leaf: ?DrawPreparePrimitivesForRendering@CTCDriverBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00771230, 18 bytes.
// Slot 11 of the class table 0x0126A79C. Callee: NGraphicAppearance::CTCGraphicAppearance::Draw 0x004BE4E0, reached by a jump.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DRAW
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCDriverBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

void CTCDriverBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    NGraphicAppearance::CTCGraphicAppearance* appearance = ParentThing->GetTCGraphicAppearance();
    if (appearance)
        appearance->Draw(info);
}
