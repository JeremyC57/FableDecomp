// std::uninitialized_fill_n<CExplosionRing*, unsigned int, CExplosionRing >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAVCExplosionRing@@IV1@@std@@YIPAVCExplosionRing@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EB5BB, 33 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<CExplosionRing>::_M_fill_insert 0x004EB494, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#include "stlport/fable_containers.h"
#include "engine/CExplosionRing.h"
template CExplosionRing* std::uninitialized_fill_n<CExplosionRing*,unsigned int,CExplosionRing >(CExplosionRing*, unsigned int, const CExplosionRing&);
