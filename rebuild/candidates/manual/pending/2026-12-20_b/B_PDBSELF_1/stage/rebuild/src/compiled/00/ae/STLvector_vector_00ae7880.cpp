// std::vector<std::set<unsigned long> >::vector(size_type n) -- STLport 4.6 sized constructor: allocate n 12-byte sets and
//   copy-construct each from one empty set temporary
// Leaf: ??0?$vector@V?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@V?$allocator@V?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@@2@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE7880, 214 bytes, thiscall, ret 4.
// Identity: FableWin.pdb name (one set = proven). Its binder CParticleProgram::OptimiseSpringOrder 0x00AE2E20 builds
//   CArray<std::set<unsigned long> >(no_particles) and emits this constructor as a pick-any COMDAT of its own.
// Shape: the shared stlport headers under the binder's opt-ins, explicitly instantiated (default flags): pick-any, comdat_cmp IDENTICAL
//   to the binder's copies (30 / 30 shared COMDATs; binder compiled with its /Gr).
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_SORT2
#define FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CParticleProgram.h"
#include "engine/CParticleDistanceConstraint.h"
template std::vector<std::set<unsigned long> >::vector(size_t);
