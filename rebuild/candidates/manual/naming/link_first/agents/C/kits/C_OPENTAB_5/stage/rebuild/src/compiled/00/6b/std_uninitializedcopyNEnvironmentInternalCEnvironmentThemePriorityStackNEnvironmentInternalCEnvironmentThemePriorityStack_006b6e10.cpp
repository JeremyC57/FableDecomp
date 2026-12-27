// std::__uninitialized_copy(NEnvironmentInternal::CEnvironmentThemePriorityStack* first, NEnvironmentInternal::CEnvironmentThemePriorityStack* last, NEnvironmentInternal::CEnvironmentThemePriorityStack* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result (placement new per element), return the end
// Leaf: ??$__uninitialized_copy@PAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@PAV12@@std@@YIPAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@PAV12@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B6E10, 46 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Name: STLport 4.6 template; its one call is at 0x006B7209 in std::vector<CEnvironmentThemePriorityStack>::_M_insert_overflow 0x006B7130.
// Callee: std::vector<CEnvironmentThemePriorityStackEntry>::vector(const vector&) 0x006B6840 at 0x006B6E27, through the compiler's own copy constructor of the
// stack, whose one member is that vector. The object keeps an unused copy of the stack's constructor.
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemePriorityStack.h"
template NEnvironmentInternal::CEnvironmentThemePriorityStack* std::__uninitialized_copy<NEnvironmentInternal::CEnvironmentThemePriorityStack*,NEnvironmentInternal::CEnvironmentThemePriorityStack* >(NEnvironmentInternal::CEnvironmentThemePriorityStack*, NEnvironmentInternal::CEnvironmentThemePriorityStack*, NEnvironmentInternal::CEnvironmentThemePriorityStack*, std::__false_type const&);
