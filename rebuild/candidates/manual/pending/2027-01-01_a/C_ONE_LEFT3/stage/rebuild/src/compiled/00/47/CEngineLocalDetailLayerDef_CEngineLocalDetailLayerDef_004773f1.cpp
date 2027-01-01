// CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef& other) -- copy constructor: the base, then the two vectors
// Leaf: ??0CEngineLocalDetailLayerDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004773F1, 51 bytes, `ret 4`, size code.
// Calls: CParentDefClassBase's copy constructor 0x0046EE98, vector<float>'s 0x00477428 (SpacingFromLayer) and vector<CEngineLocalDetailObjectDef>'s 0x004774D6 (Objects).
// The class comes from the shared header; the members are named in Ego_r.pdb. Class table 0x012362E4 (RTTI).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CENGINELOCALDETAILLAYERDEF_COPY_CTOR_DECL
#include "engine/CEngineLocalDetailObjectDef.h"
#include "engine/CEngineLocalDetailLayerDef.h"

CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef& other)
    : CParentDefClassBase(other)
    , SpacingFromLayer(other.SpacingFromLayer)
    , Objects(other.Objects)
{
}
