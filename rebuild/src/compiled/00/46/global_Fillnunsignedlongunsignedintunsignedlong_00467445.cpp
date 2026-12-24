// std::uninitialized_fill_n<CBrainBehaviour*, unsigned int, CBrainBehaviour >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAVCBrainBehaviour@@IV1@@std@@YIPAVCBrainBehaviour@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00467445, 32 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<CBrainBehaviour>::_M_fill_insert 0x0046730F, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBrainBehaviour.h"
template CBrainBehaviour* std::uninitialized_fill_n<CBrainBehaviour*,unsigned int,CBrainBehaviour >(CBrainBehaviour*, unsigned int, const CBrainBehaviour&);
