// std::__uninitialized_copy for CCombatAction -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PBVCCombatAction@@PAV1@@std@@YIPAVCCombatAction@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B2580, __fastcall, `ret 8`.
// Identity: called by the landed vector<CCombatAction>::operator= 0x008B3180, which binds it under this name.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CCombatAction.h"
template CCombatAction* __fastcall std::__uninitialized_copy(const CCombatAction*, const CCombatAction*, CCombatAction*, const std::__false_type&);
