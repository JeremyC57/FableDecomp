// struct std::pair<class CCharString, class CScriptInfo> * __fastcall std::__uninitialized_fill_n<struct std::pair<class CCharString, class CScriptInfo> *, unsigned int, struct std::pair<class CCharStri
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@VCScriptInfo@@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@VCScriptInfo@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB6160; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00CB6FD0 (CScriptInfo>>>::_M_insert_overflow) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@VCScriptInfo@@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@VCS....
// Model: the caller 0x00CB6FD0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptInfo.h"
template std::pair<CCharString, CScriptInfo> * __fastcall std::__uninitialized_fill_n<std::pair<CCharString, CScriptInfo> *, unsigned int, std::pair<CCharString, CScriptInfo> >(std::pair<CCharString, CScriptInfo> *, unsigned int, std::pair<CCharString, CScriptInfo> const &, std::__false_type const &);
