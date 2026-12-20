// std::__uninitialized_copy<CLipSyncPhoneme*, CLipSyncPhoneme*>(first, last, result, const __false_type&) -- STLport 4.6 _uninitialized.h: placement copy-construct [first, last) of 12-byte lip-sync phonemes (CCharString copy, two words) into raw storage at result, return the end.
// Leaf: ??$__uninitialized_copy@PAVCLipSyncPhoneme@@PAV1@@std@@YIPAVCLipSyncPhoneme@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A48670, 58 bytes, __fastcall (first ecx, last edx), ret 8. RELOCATION_MATCH; __fastcall through the header's existing
//   FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 opt-in (no per-row flag). Element engine/CLipSyncPhoneme.h (Ego_r.pdb: Symbol +0, ID +4, Weight +8).
// Identity: spelt as its caller vector<CLipSyncPhoneme>::_M_insert_overflow 0x00A4A710 binds it (two calls; reloc_bindings); 4 / 4 shared COMDATs comdat_cmp
//   IDENTICAL to 0x00A4A710. The old row spelt the const-first instance, which is 0x00A488C0's (byte twin, bound there by 0x00A49C60 / 0x00A4A520).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CLipSyncPhoneme.h"
template CLipSyncPhoneme* FABLE_FASTCALL std::__uninitialized_copy<CLipSyncPhoneme*, CLipSyncPhoneme*>(CLipSyncPhoneme*, CLipSyncPhoneme*, CLipSyncPhoneme*, const std::__false_type&);
