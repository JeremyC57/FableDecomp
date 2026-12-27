// NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::~CTCGraphicAppearanceReplaceableMesh() -- leaves the graphic appearance of the thing, unless the thing is
//   dead
// Leaf: ??1CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A66F0, 79 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCGraphicAppearance::UnregisterComponent 0x004C0000, CTCBase::~CTCBase 0x00686830.
// Class tables: 0x0126CB7C and 0x0126CB60; CAGraphicAppearanceComponent 0x0125A170.
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEREPLACEABLEMESH
#define FABLE_RETAIL_CTCREPLACEABLEMESH_PASS22
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceReplaceableMesh.h"

namespace NGraphicAppearance {

CTCGraphicAppearanceReplaceableMesh::~CTCGraphicAppearanceReplaceableMesh()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}

}
