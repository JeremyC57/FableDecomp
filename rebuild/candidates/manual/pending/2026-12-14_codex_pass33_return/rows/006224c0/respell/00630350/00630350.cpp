#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
// Leaf: ??0CUIStateDef@NUISystem@@QAE@XZ
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"

namespace NUISystem {
CUIStateDef::CUIStateDef()
{
    GraphicIndex = 0;
    Position.X = 0.0f;
    Position.Y = 0.0f;
    StateChangeType = STATE_CHANGE_SIMULTANEOUS;
    Zoom.X = 1.0f;
    Zoom.Y = 1.0f;
    Colour.R = 1.0f;
    Colour.G = 1.0f;
    Colour.B = 1.0f;
    Colour.A = 1.0f;
    UpdateTime = -1.0f;
    StateChangeFlag = 7;
    LinearChange = false;
}
}

// CUIStateDef is constructed by vector resizing in the native UI definition reader.
template void std::vector<NUISystem::CUIStateDef>::resize(unsigned);
