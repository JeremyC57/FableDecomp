// Leaf: ??0?$_STLP_alloc_proxy@PAVCHeroSoulsCreatureDef@@V1@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAE@ABV?$allocator@VCHeroSoulsCreatureDef@@@1@PAVCHeroSoulsCreatureDef@@@Z
// Name fix (PB1, kit PB1_TINST_1): self respelt from ?Init@T@@QAEPAU1@HH@Z to ??0?$_STLP_alloc_proxy@PAVCHeroSoulsCreatureDef@@V1@V?
//   $allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAE@ABV?$allocator@VCHeroSoulsCreatureDef@@@1@PAVCHeroSoulsCreatureDef@@@Z, the
//   STLport 4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names
//   line), which the landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit
//   instantiation (grade MATCH at HEAD probe); the row-local model is retired.
// Store the SECOND stack argument at this+0 and return `this`; the first is
// unused. __fastcall this=ecx (ret 8).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x00F28E00 is.
template std::_STLP_alloc_proxy<CHeroSoulsCreatureDef*, CHeroSoulsCreatureDef, std::allocator<CHeroSoulsCreatureDef> >::_STLP_alloc_proxy(std::allocator<CHeroSoulsCreatureDef> const&, CHeroSoulsCreatureDef*);
