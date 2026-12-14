// C3DAnimationSequence::SetProbability  @ 0x00c1bc70
// Retail shape:
//   fld  dword ptr [esp+4]        ; float param
//   push esi
//   fmul dword ptr [0x12b322c]    ; * float literal in rdata
//   mov  esi, ecx                 ; this
//   call 0xbfea70                 ; _ftol-style: consume st0 -> eax
//   mov  word ptr [esi+0xe], ax   ; store low 16 bits
//   ret 4
//
// i.e. this->m_field_e = (short)(long)(param * SCALE);
// SCALE is a float literal (rdata memory operand of fmul), NOT an extern
// global -- an extern global makes VC7.1 fld the global first (wrong order).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x12b322c holds the retail float literal; value is reloc-masked for parity.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bc70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetProbability@CSoundPlayParameters@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: matching LHA::CResourceOptions input at 00C16310 and packed field in CSoundPlayParameters.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

void CSoundPlayParameters::SetProbability(float probability)
{
    ProbabilityCode = (unsigned short)(long)(probability * 65535.0f);
}
