// std::__destroy_aux for std::vector<ParticleAndEndPoints, std::allocator<ParticleAndEndPoints> > -- STLport 4.6
// Leaf: ??$__destroy_aux@PAV?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@std@@@std@@YIXPAV?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076BD70, length 83 bytes, `ret 4`.
// Callees: CCharString::~CCharString @ 0x0099EAE0, free @ 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/ParticleAndEndPoints.h"
template void __fastcall std::__destroy_aux(std::vector<ParticleAndEndPoints, std::allocator<ParticleAndEndPoints> >*, std::vector<ParticleAndEndPoints, std::allocator<ParticleAndEndPoints> >*, const std::__false_type&);
