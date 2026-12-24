// std::uninitialized_fill_n<EWeaponClass*, unsigned int, EWeaponClass >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAW4EWeaponClass@@IW41@@std@@YIPAW4EWeaponClass@@PAW41@IABW41@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046420B, 27 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<EWeaponClass>::_M_fill_insert 0x00464100, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#include "stlport/fable_containers.h"
#include "engine/EWeaponClass.h"
template EWeaponClass* std::uninitialized_fill_n<EWeaponClass*,unsigned int,EWeaponClass >(EWeaponClass*, unsigned int, const EWeaponClass&);
