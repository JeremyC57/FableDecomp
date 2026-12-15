// std::vector<std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> >::~vector() -- destroy the elements, free the block.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC2D7, 35 bytes, a COMDAT of the CTCInventoryClothing object (/Gr /Os); 0x005B9641 destroys its
//   mesh_and_morphs local with it, and its object emits this instance byte-equal (pk_all EQ).
// Advisor kit r20 (2026-12-15): ported from the stand-in `OnReadFinished(AutoTinyActiveFile*)` (no source names it) onto the STLport
//   vector header. Text: the Codex pass 33 respell unit rows/005b9641/respell/005bc2d7, read as text. STLport spelling.
// Leaf: ??1?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@QAE@XZ
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
typedef pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> MeshEntry;
template vector<MeshEntry>::~vector();
}
