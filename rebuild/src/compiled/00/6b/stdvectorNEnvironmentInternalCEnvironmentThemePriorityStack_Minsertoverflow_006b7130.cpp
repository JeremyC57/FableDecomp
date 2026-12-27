// std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStack>::_M_insert_overflow(iterator, const value_type&, const __false_type&, size_type, bool) -- the growth of CEnvironment::PriorityStackChannels
// Leaf: ?_M_insert_overflow@?$vector@VCEnvironmentThemePriorityStack@NEnvironmentInternal@@V?$allocator@VCEnvironmentThemePriorityStack@NEnvironmentInternal@@@std@@@std@@IAEXPAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B7130, 286 bytes, `ret 14h`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, vector<CEnvironmentThemePriorityStackEntry>::vector(const vector&) 0x006B6840 for each stack,
//   __uninitialized_copy 0x006B6E10 for the tail, __destroy_aux 0x006B6F50.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CEnvironmentThemePriorityStack.h"

template void std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStack>::_M_insert_overflow(NEnvironmentInternal::CEnvironmentThemePriorityStack*, const NEnvironmentInternal::CEnvironmentThemePriorityStack&, const std::__false_type&, unsigned int, bool);
