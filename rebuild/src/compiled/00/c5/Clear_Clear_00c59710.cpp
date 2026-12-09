// CSalBaseVoice::Release() -- vftable slot 2 of the GameCODA base voice (0x012B5C10): m_ffParams (+0x2C) = 0x80000000 (released)
// Leaf: ?Release@CSalBaseVoice@@UAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59710, 8 bytes, thiscall, `mov dword ptr [ecx+2Ch],80000000h ; ret`.
// Retail references: slot 2 of 0x012B5C10 (0x012B5C18), the call in ~CSalBaseVoice 0x00C3F407 and the tail `jmp` of
//   ?Release@CSalSwBaseVoice 0x00C5A208.
// Name: best-evidence, one-source:gamecoda-sdk. GameCODA SDK 2.10 CODAApi.lib Release SalBaseVoice.obj defines
//   ?Release@CSalBaseVoice@@UAEXXZ as a byte-identical 8-byte COMDAT. Slot 2 is Release in the retail order (R-NFB4-1,
//   FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER: slot 3 0x00C3F460 is SetBuffer, T3 nf445 "header" line). No PDB set names it. Was the
//   descriptive stand-in ?Stop@CCodaVoice@@UAEXXZ.
// Model: engine/CSalBaseVoice.h (shared header).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#include "engine/CSalBaseVoice.h"

void CSalBaseVoice::Release()
{
    m_ffParams = 0x80000000;
}
