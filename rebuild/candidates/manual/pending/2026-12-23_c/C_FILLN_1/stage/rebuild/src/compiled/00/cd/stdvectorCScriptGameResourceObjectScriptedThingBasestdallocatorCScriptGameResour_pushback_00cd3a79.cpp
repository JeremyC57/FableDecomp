// std::vector<CScriptGameResourceObjectScriptedThingBase>::push_back(const CScriptGameResourceObjectScriptedThingBase&)
// Leaf: ?push_back@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAEXABVCScriptGameResourceObjectScriptedThingBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD3A79, oracle length 56 bytes.
// STLport 4.6 _vector.h push_back: with spare capacity the element is copy-constructed at _M_finish through the out-of-line copy constructor
//   0x00905330, otherwise _M_insert_overflow 0x00CD36DF is called for one element at the end.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template void std::vector<CScriptGameResourceObjectScriptedThingBase>::push_back(const CScriptGameResourceObjectScriptedThingBase&);
