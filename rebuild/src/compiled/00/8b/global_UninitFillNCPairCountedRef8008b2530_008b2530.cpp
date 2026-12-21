// class CCombatAction * __fastcall std::__uninitialized_fill_n<class CCombatAction *, unsigned int, class CCombatAction>(class CCombatAction *, unsigned int, class CCombatAction const &, struct std::__f
// Leaf: ??$__uninitialized_fill_n@PAVCCombatAction@@IV1@@std@@YIPAVCCombatAction@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B2530; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x008B3350 (CCombatAction>>::_M_insert_overflow) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UninitFillN_CPairCountedRef8_008b2530@@YIPAUCPairCountedRef8@@PAU1@KABU1@UCRetailAllocator@@@Z.
// Model: the caller 0x008B3350's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"                        
template CCombatAction * __fastcall std::__uninitialized_fill_n<CCombatAction *, unsigned int, CCombatAction>(CCombatAction *, unsigned int, CCombatAction const &, std::__false_type const &);
