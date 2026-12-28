// std::vector<CCountedPointer<CParticleSimulation> >::resize(size_type n, const value_type& x) -- shorter: erase the tail and destroy it; longer: insert copies of x at the end
// Leaf: ?resize@?$vector@V?$CCountedPointer@VCParticleSimulation@@@@V?$allocator@V?$CCountedPointer@VCParticleSimulation@@@@@std@@@std@@QAEXIABV?$CCountedPointer@VCParticleSimulation@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B83FC0, 88 bytes, thiscall, `ret 8`. STLport 4.6 stl/_vector.h.
// The element: erase 0x00B83D30 and reserve 0x00B83970 use the CParticleSimulation helpers of the counted pointer.
// Callees: __copy and __destroy_aux (both __fastcall; from the expanded erase) and _M_fill_insert 0x00B83B00, all out of line.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CParticleSimulation;

template void std::vector<CCountedPointer<CParticleSimulation> >::resize(unsigned int, const CCountedPointer<CParticleSimulation>&);
