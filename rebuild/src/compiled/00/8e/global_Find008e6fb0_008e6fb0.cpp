// std::__find(first, last, value, random_access_iterator_tag) for const EWeaponClass* -- STLport 4.6: four-way unrolled scan with a switch on the remainder
// Leaf: ??$__find@PBW4EWeaponClass@@W41@@std@@YIPBW4EWeaponClass@@PBW41@0ABW41@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E6FB0, 112 bytes. Fastcall: first in ecx, last in edx, the value by reference and the unused tag on the stack (`ret 8`).
// Caller: CMeleeCombatAbilityDef::IsAbilityValid 0x008E7040, a const member, on its ValidWeaponClasses vector: begin() of a const vector gives const EWeaponClass*.
// B_SH_VECOVF_POD (2026-12-22): the body is the shared stlport/fable_containers.h one, instantiated on the real element type; the row-local model is gone. Bytes unchanged.
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/EWeaponClass.h"
namespace std { template const EWeaponClass* FABLE_FASTCALL __find<const EWeaponClass*,EWeaponClass>(const EWeaponClass*,const EWeaponClass*,const EWeaponClass&,const random_access_iterator_tag&); }
