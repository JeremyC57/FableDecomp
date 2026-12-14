// Flags: /O2 /Oy /W3
// Leaf: ?_M_insert_overflow@?$vector@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@$$CBVCThing@@@@ABV3@ABU__false_type@2@I_N@Z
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
template void std::vector<Handle>::_M_insert_overflow(Handle*,const Handle&,const std::__false_type&,unsigned int,bool);
