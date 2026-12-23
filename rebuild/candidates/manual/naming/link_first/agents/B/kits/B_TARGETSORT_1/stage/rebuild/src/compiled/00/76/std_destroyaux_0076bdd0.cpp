// std::__destroy_aux for std::vector<AttackParticleAndEndPoints, std::allocator<AttackParticleAndEndPoints> > -- STLport 4.6
// Leaf: ??$__destroy_aux@PAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@@std@@YIXPAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076BDD0, length 91 bytes, `ret 4`.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10, CCharString::~CCharString @ 0x0099EAE0,
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/AttackParticleAndEndPoints.h"
template void __fastcall std::__destroy_aux(std::vector<AttackParticleAndEndPoints, std::allocator<AttackParticleAndEndPoints> >*, std::vector<AttackParticleAndEndPoints, std::allocator<AttackParticleAndEndPoints> >*, const std::__false_type&);
