#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_COPY_PASS33
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_C2DVECTOR_COPY
#define FABLE_RETAIL_CRESOURCE_CTOR
#define FABLE_RETAIL_CDEFPOINTEEBASE_CTOR_INLINE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
// Leaf: ??0CUIStateDef@NUISystem@@QAE@ABV01@@Z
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

namespace std {template<> vector<unsigned long >::vector(const vector<unsigned long >&);}
namespace std {template<> vector<std::pair<unsigned long,CDefClassBase::CSubDefInfo> >::vector(const vector<std::pair<unsigned long,CDefClassBase::CSubDefInfo> >&);}
#define FABLE_RETAIL_PARENTDEF_ORIGINAL_COPY_BODY_PASS33
#include "engine/CParentDefClassBase.h"

namespace NUISystem {
CUIStateDef::CUIStateDef(const CUIStateDef& other)
    : CParentDefClassBase(other), GraphicIndex(other.GraphicIndex), StateChangeFlag(other.StateChangeFlag),
      StateChangeType(other.StateChangeType), Position(other.Position), Zoom(other.Zoom), Colour(other.Colour),
      UpdateTime(other.UpdateTime), ChildrenNotAffected(other.ChildrenNotAffected), LinearChange(other.LinearChange)
{
}
}

// CUIStateDef is constructed by vector resizing in the native UI definition reader.
template void std::vector<NUISystem::CUIStateDef>::resize(unsigned);
