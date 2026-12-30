// std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>, scalar deleting destructor -- destroys the morph set (+0x0C), then frees the pair for bit 0 of the flags
// Leaf: ??_G?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC277, 31 bytes, `ret 4`; size-optimised TU. Caller: std::__destroy_aux 0x005BC29E.
// Callees: ~vector<CEngineTextureMorph> 0x005BC0D3, operator delete 0x00BFE9BC.
// Form: STLport's std::_Destroy of the pair calls it; the compiler writes the deleting destructor for that call.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_containers.h"
template void std::_Destroy(std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>*);
