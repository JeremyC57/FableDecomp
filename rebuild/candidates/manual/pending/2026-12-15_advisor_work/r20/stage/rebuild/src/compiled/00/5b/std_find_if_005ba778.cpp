// std::find_if over the inventory mesh list -- STLport 4.6 find_if: forward to the random-access __find_if with the predicate.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA778, 19 bytes, __fastcall, a COMDAT of the CTCInventoryClothing object (/Gr /Os); its caller is
//   0x005B9641 (DrawPreparePrimitivesForRendering), whose object emits this instance byte-equal (pk_all EQ).
// Advisor kit r20 (2026-12-15): ported from the stand-in `_FableUmove_005ba778` ("vector<EWeaponClass>::_Umove", a propagated label) onto
//   engine/NGraphicAppearance_CMeshInfo.h's predicate classes (FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33, the classes 0x005B9641 defines)
//   and stlport/fable_algorithm.h. Text: the Codex pass 33 respell unit rows/005b9641/respell/005ba778, read as text. STLport spelling.
// Leaf: ??$find_if@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@VCIsMeshAndMorphInfoWithIndex@@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@0VCIsMeshAndMorphInfoWithIndex@@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_algorithm.h"

template std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet>* __fastcall std::find_if(std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet>*, std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet>*, CIsMeshAndMorphInfoWithIndex);
