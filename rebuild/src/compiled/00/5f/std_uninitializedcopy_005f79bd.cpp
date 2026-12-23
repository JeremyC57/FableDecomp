// std::__uninitialized_copy for EHeroAbility -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAW4EHeroAbility@@PAW41@@std@@YIPAW4EHeroAbility@@PAW41@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F79BD, length 31 bytes, `ret 8`.
// Element: a 4-byte class-type value (one dword copied through esi), taking STLport's `__false_type` placement path.
// Its class is not established (callers 0x005F9495 / 0x005F9633 vector reallocation helpers): descriptive name.
// Size TU: unaligned body, no loop-head padding -- `#pragma optimize("s", on)`.
// Byte twin: 0x005BA146 (separate COMDAT copy; distinct element namespace keeps one symbol per address).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
template EHeroAbility* __fastcall std::__uninitialized_copy(EHeroAbility*, EHeroAbility*, EHeroAbility*, const std::__false_type&);
