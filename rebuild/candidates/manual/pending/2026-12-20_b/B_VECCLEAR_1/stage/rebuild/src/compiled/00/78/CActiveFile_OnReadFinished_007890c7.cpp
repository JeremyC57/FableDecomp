// std::vector<std::pair<CIntelligentPointer<CThing>, long> >::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007890C7, 35 bytes, thiscall; size TU
// Identity: its only caller is the landed _M_insert_overflow 0x007893AE of this vector.
// Callees: __destroy_aux<pair<CIntelligentPointer<CThing>, long>*> 0x004DBE73, free 0x00BFEA14.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<std::pair<CIntelligentPointer<CThing>, long> >::_M_clear();
