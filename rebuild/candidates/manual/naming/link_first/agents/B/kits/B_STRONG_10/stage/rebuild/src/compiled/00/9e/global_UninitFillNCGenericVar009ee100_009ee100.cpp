// std::__uninitialized_fill_n for CGenericVar -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCGenericVar@@IV1@@std@@YIPAVCGenericVar@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EE100, length 82 bytes, `ret 8`.
// Callers: one site, 0x009EFB12 in the landed vector<Element>::_M_insert_overflow 0x009EFA50 (its same-TU
//   `__uninitialized_fill_n` stand-in is this body; the element's word/string/word/word/byte/word copy matches).
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Identity: the catalog label `_Uninit_fill_n<pair<CCharString, CScriptInfo>*, ...>` is propagated. The vtable stored at +0
//   is 0x0129C3E4 = CGenericVar (rtti-vtables.tsv); Ego_r.pdb CGenericVar (28 bytes): vptr +0x00, Type +0x04, ValString
//   +0x08, ValSLONG +0x0C, ValULONG +0x10, ValBool +0x14, ValFloat +0x18.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CGenericVar.h"
#include "stlport/fable_containers.h"
template CGenericVar* __fastcall std::__uninitialized_fill_n(CGenericVar*, unsigned int, const CGenericVar&, const std::__false_type&);
