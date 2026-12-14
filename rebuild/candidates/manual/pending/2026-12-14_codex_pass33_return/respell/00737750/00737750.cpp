// Flags: /O2 /Oy /W3
// Leaf: ??$__uninitialized_copy@PAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@@std@@YIPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@00ABU__false_type@0@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> Handle;
template Handle* __fastcall std::__uninitialized_copy(Handle*,Handle*,Handle*,const std::__false_type&);
