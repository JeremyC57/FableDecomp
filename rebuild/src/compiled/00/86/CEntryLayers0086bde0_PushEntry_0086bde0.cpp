// CEntryLayers_0086bde0::PushEntry(long layer, long a, long b) -- append a fresh body-part mesh {a, b, empty texture map} to the mesh array of layer `layer`
// Leaf: ?PushEntry@CEntryLayers_0086bde0@@QAEXJJJ@Z
// Retail: Fable.exe @ 0x0086BDE0, 83 bytes (`ret 0Ch`).
// Callees: std::vector<CRandomAppearanceMorph::CBodyPartMesh>::push_back @ 0x0086E880, free 0x00BFEA14 (the temporary's map storage).
// Identity: no direct callers, so the owner's name is descriptive; `this` starts with the array of arrays (`lea edx,[eax+eax*2] ; lea ecx,[first+edx*4]`).
// Shape: the element is a temporary in the 0x18-byte frame; its inline destructor frees the map storage when non-null.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_CBODYPARTMESH_CTOR_ONE
#include "engine/CRandomAppearanceMorph.h"

struct CEntryLayers_0086bde0 {
    CArray<CArray<CRandomAppearanceMorph::CBodyPartMesh> > m_layers;     // +0x00

    void PushEntry(long layer, long a, long b);
};

void CEntryLayers_0086bde0::PushEntry(long layer, long a, long b)
{
    m_layers[layer].push_back(CRandomAppearanceMorph::CBodyPartMesh(a, b));
}
