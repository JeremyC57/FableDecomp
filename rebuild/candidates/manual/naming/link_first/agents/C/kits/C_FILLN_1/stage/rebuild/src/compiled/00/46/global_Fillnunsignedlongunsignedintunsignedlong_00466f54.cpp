// std::uninitialized_fill_n<CBrainUpdateZone*, unsigned int, CBrainUpdateZone >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAVCBrainUpdateZone@@IV1@@std@@YIPAVCBrainUpdateZone@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00466F54, 32 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<CBrainUpdateZone>::_M_fill_insert 0x00466E1E, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_FLIGHT_PASS29
#include "stlport/fable_containers.h"
#include "engine/CBrainUpdateZone.h"
template CBrainUpdateZone* std::uninitialized_fill_n<CBrainUpdateZone*,unsigned int,CBrainUpdateZone >(CBrainUpdateZone*, unsigned int, const CBrainUpdateZone&);
