// std::__uninitialized_copy<CCountedPointer<CParticleSimulation>*, CCountedPointer<CParticleSimulation>*>(first, last, result, __false_type) -- copy-construct a range of counted pointers
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VCParticleSimulation@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCParticleSimulation@@@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B82CC0, 50 bytes, /Gr TU, speed mode, `ret 8`.
// Identity: called by std::vector<CCountedPointer<CParticleSimulation> >::_M_insert_overflow 0x00B83970 and _M_fill_insert 0x00B83B00, which name this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00B82D00).
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CParticleSimulation.h"
template CCountedPointer<CParticleSimulation>* std::__uninitialized_copy<CCountedPointer<CParticleSimulation>*,CCountedPointer<CParticleSimulation>* >(CCountedPointer<CParticleSimulation>*, CCountedPointer<CParticleSimulation>*, CCountedPointer<CParticleSimulation>*, const std::__false_type&);
