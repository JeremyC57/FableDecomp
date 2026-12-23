// Leaf: ?_M_fill_insert@?$vector@V?$CCountedPointer@VCParticleSimulation@@@@V?$allocator@V?$CCountedPointer@VCParticleSimulation@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCParticleSimulation@@@@IABV3@@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CParticleSimulation.h"
template void std::vector<CCountedPointer<CParticleSimulation>, std::allocator<CCountedPointer<CParticleSimulation> > >::_M_fill_insert(CCountedPointer<CParticleSimulation> *, unsigned int, CCountedPointer<CParticleSimulation> const &);
