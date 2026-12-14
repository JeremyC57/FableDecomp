// Leaf: ??4CParentDefClassBase@@QAEAAV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"
namespace {
typedef CParentDefClassBase& (CParentDefClassBase::*Assignment)(const CParentDefClassBase&);
static Assignment const& assign = &CParentDefClassBase::operator=;
}
