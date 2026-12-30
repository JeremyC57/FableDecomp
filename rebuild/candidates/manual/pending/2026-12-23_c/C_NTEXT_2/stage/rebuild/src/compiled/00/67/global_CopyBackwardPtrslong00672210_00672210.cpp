// std::__copy_backward_ptrs(ENavigatorType* first, ENavigatorType* last, ENavigatorType* result, const __false_type&) -- STLport 4.6: a counted copy from the back
// Leaf: ??$__copy_backward_ptrs@PAW4ENavigatorType@@PAW41@@std@@YIPAW4ENavigatorType@@PAW41@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00672210, 36 bytes, `__fastcall`, `ret 8`. Caller: std::__linear_insert 0x006721C0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThingCreatureDef.h"
template ENavigatorType* std::__copy_backward_ptrs(ENavigatorType*, ENavigatorType*, ENavigatorType*, const std::__false_type&);
