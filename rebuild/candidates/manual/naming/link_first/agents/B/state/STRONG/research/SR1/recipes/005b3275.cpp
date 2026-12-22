// Leaf: ?_M_insert_overflow@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
template void std::vector<CDefPointer<const CThingBaseDef> >::_M_insert_overflow(CDefPointer<const CThingBaseDef>*, const CDefPointer<const CThingBaseDef>&, const std::__false_type&, unsigned int, bool);
