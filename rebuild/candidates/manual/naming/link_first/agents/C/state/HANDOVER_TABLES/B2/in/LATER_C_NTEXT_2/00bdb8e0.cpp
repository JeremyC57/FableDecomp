// std::vector::_M_insert_overflow(Element* position,const Element& value,const __false_type&,unsigned int count,bool atEnd) -- Grow storage and insert copies.
// Leaf: ?_M_insert_overflow@?$vector@VCVertexShaderConstant@@V?$allocator@VCVertexShaderConstant@@@std@@@std@@IAEXPAVCVertexShaderConstant@@ABV3@ABU__false_type@2@I_N@Z
// Identity: Own uninitialized-copy00bdb6d0 also used by CEngineVSConstantLayoutBasic ctor00bdbb70, original ReservedPresets at+320; fill00bdb710 is N148.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDB8E0.
// Form: as row 0x0098D240 (the same template function, other types), shared headers.
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "engine/CVertexShaderConstant.h"
template void std::vector<CVertexShaderConstant, std::allocator<CVertexShaderConstant> >::_M_insert_overflow(CVertexShaderConstant *, CVertexShaderConstant const &, std::__false_type const &, unsigned int, bool);
