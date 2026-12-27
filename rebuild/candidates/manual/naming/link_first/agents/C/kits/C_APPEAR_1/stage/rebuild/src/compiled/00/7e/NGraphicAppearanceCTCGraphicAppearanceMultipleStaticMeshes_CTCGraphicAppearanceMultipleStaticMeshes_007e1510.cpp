// NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::~CTCGraphicAppearanceMultipleStaticMeshes() -- leaves the graphic appearance of the thing, unless the
//   thing is dead
// Leaf: ??1CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E1510, 95 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCGraphicAppearance::UnregisterComponent 0x004C0000, CTCBase::~CTCBase 0x00686830.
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

CTCGraphicAppearanceMultipleStaticMeshes::~CTCGraphicAppearanceMultipleStaticMeshes()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}

}
