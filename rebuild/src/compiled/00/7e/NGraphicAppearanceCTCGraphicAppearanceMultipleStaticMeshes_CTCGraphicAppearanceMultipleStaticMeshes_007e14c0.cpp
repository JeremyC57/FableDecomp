// NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::CTCGraphicAppearanceMultipleStaticMeshes(CThing& thing) -- no meshes yet; registers with the graphic
//   appearance of the thing
// Leaf: ??0CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E14C0, 67 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CTCGraphicAppearance::RegisterComponent 0x004BD390.
// Class tables: 0x0126FFCC and 0x0126FFB4; CAGraphicAppearanceComponent 0x0125A170.
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceMultipleStaticMeshes.h"

namespace NGraphicAppearance {

CTCGraphicAppearanceMultipleStaticMeshes::CTCGraphicAppearanceMultipleStaticMeshes(CThing& thing)
    : CTCBase(thing)
{
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
}

}
