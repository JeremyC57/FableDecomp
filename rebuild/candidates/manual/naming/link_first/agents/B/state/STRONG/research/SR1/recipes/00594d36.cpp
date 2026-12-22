// Leaf: ?_M_insert_overflow@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CContextSensitiveItemDef;
template void std::vector<std::pair<long, CDefPointer<const CContextSensitiveItemDef> > >::_M_insert_overflow(std::pair<long, CDefPointer<const CContextSensitiveItemDef> >*, const std::pair<long, CDefPointer<const CContextSensitiveItemDef> >&, const std::__false_type&, unsigned int, bool);
