// std::__uninitialized_fill_n(CParticleConstraintDebugLine* first, unsigned int n, const CParticleConstraintDebugLine& x, tag) -- STLport 4.6 _uninitialized.h: copy-construct n copies of x into raw storage at first, return the end
// Leaf: ??$__uninitialized_fill_n@PAVCParticleConstraintDebugLine@@IV1@@std@@YIPAVCParticleConstraintDebugLine@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE4EE0, 52 bytes, `__fastcall`: first in ecx, n in edx, the address of x and the tag on the stack, `ret 8`.
// Identity: its one call stands in 0x00AE6C70, vector<CParticleConstraintDebugLine>::_M_insert_overflow (the new elements); the evidence for the element is there.
// Form: explicit instantiation of the template of stlport/fable_containers.h.
#include "stlport/fable_containers.h"
#include "engine/CParticleConstraintDebugLine.h"
template CParticleConstraintDebugLine* std::__uninitialized_fill_n<CParticleConstraintDebugLine*, unsigned int, CParticleConstraintDebugLine>(CParticleConstraintDebugLine*, unsigned int, CParticleConstraintDebugLine const&, std::__false_type const&);
