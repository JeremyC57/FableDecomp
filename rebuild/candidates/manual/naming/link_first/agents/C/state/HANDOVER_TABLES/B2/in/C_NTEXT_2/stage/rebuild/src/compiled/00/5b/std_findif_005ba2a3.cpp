// Leaf: ??$__find_if@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@VCIsMeshAndMorphInfoWithIndex@@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@0VCIsMeshAndMorphInfoWithIndex@@ABUrandom_access_iterator_tag@0@@Z
// std::__find_if(pair<CMeshInfo, CEngineTextureMorphSet>* first, last, CIsMeshAndMorphInfoWithIndex pred, const random_access_iterator_tag&)
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA2A3, 105 bytes, __fastcall, a COMDAT of the CTCInventoryClothing object. Only caller: the find_if forwarder 0x005BA778.
// Body: STLport 4.6 _algo.c random-access __find_if of stlport/fable_algorithm.h (the predicate by value, one key member; the unread category tag).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_algorithm.h"

#pragma optimize("s", on)
typedef std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> TElement;
template TElement* FABLE_FASTCALL std::__find_if<TElement*, CIsMeshAndMorphInfoWithIndex>(TElement*, TElement*, CIsMeshAndMorphInfoWithIndex, const std::random_access_iterator_tag&);
