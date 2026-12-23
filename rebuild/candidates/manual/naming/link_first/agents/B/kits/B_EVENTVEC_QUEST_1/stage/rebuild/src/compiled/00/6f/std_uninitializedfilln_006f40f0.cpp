// class CDefendingCombatantInfo::CCombatRing * __fastcall std::__uninitialized_fill_n<class CDefendingCombatantInfo::CCombatRing>(class CDefendingCombatantInfo::CCombatRing *, unsigned int, class CDefen
// Leaf: ??$__uninitialized_fill_n@PAVCCombatRing@CDefendingCombatantInfo@@IV12@@std@@YIPAVCCombatRing@CDefendingCombatantInfo@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F40F0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x006F4750 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__uninitialized_fill_n@PAVCCombatRing@CDefendingCombatantInfo@@IV12@@std@@YIPAVCCombatRing@CDefendingCombat....
// Model: the caller 0x006F4750's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefendingCombatantInfo.h"
template CDefendingCombatantInfo::CCombatRing* __fastcall std::__uninitialized_fill_n(CDefendingCombatantInfo::CCombatRing*, unsigned int, const CDefendingCombatantInfo::CCombatRing&, const std::__false_type&);
