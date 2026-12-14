#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CUISTATEDEF_EXTERNAL_DTOR_WITH_OVERRIDES
// Leaf: ??$__uninitialized_copy@PBVCUIStateDef@NUISystem@@PAV12@@std@@YIPAVCUIStateDef@NUISystem@@PBV12@0PAV12@ABU__false_type@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
namespace std {
typedef NUISystem::CUIStateDef State;
template State* FABLE_FASTCALL __uninitialized_copy(const State*, const State*, State*, const __false_type&);
}
