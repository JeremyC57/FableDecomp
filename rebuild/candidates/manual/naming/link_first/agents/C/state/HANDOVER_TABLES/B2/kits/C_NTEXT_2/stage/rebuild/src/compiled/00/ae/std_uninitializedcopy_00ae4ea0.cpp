// std::__uninitialized_copy(CParticleConstraintDebugLine* first, CParticleConstraintDebugLine* last, CParticleConstraintDebugLine* result, tag) -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result, return the end
// Leaf: ??$__uninitialized_copy@PAVCParticleConstraintDebugLine@@PAV1@@std@@YIPAVCParticleConstraintDebugLine@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE4EA0, 56 bytes, `__fastcall`: first in ecx, last in edx, result and the tag on the stack, `ret 8`.
// Identity: its two calls stand in 0x00AE6C70, vector<CParticleConstraintDebugLine>::_M_insert_overflow (head and tail of the old block); the evidence for the element is there.
// Form: explicit instantiation of the template of stlport/fable_containers.h.
#include "stlport/fable_containers.h"
#include "engine/CParticleConstraintDebugLine.h"
template CParticleConstraintDebugLine* std::__uninitialized_copy<CParticleConstraintDebugLine*, CParticleConstraintDebugLine*>(CParticleConstraintDebugLine*, CParticleConstraintDebugLine*, CParticleConstraintDebugLine*, std::__false_type const&);
