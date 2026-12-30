// std::__copy_ptrs over EHeroAbility -- hands the range to the counted loop
// Leaf: ??$__copy_ptrs@PAW4EHeroAbility@@PAW41@@std@@YIPAW4EHeroAbility@@PAW41@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F823B, oracle length 21 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// are passed to the __fastcall helper @ 0x005F7B76 together with a 1-byte empty tag
// temporary that VC homes in the high byte of the (dead) second argument's slot; the helper's
// result rides through eax. The manifest label (`_Copy_impl<CArray<...>>`) is propagated.
// One of 46 bodies of this shape.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "rebuild_abi.h"
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
typedef EHeroAbility TElem;
template TElem* FABLE_FASTCALL std::__copy_ptrs(TElem*, TElem*, TElem*, const std::__false_type&);
