// CSalBaseVoice::CSalBaseVoice() -- the GameCODA base voice's constructor: the CSalVoice base (inlined: CCodaObject(), vftable), the
//   CSalBaseVoice vftable 0x012B5C10, and m_ffParams (+0x2C) = 0x80000000 (the "released" bit alone)
// Leaf: ??0CSalBaseVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59BA0, 25 bytes, thiscall, returns `this`. Two retail callers: ??0CSalSwBaseVoice
//   0x00C5B1BF (landed as the stand-in ??0CSoftwareVoice) and 0x00C72603 (the hardware voice constructor 0x00C72600).
// Retail bytes:  push esi ; mov esi,ecx ; call ??0CCodaObject (0x00C4CF20) ; mov dword ptr [esi],offset ??_7CSalBaseVoice@@6B@ ;
//   mov dword ptr [esi+2Ch],80000000h ; mov eax,esi ; pop esi ; ret
// Name: best-evidence, one-source:gamecoda-sdk. GameCODA SDK 2.10 CODAApi.lib Release SalBaseVoice.obj defines ??0CSalBaseVoice@@QAE@XZ as
//   a 25-byte COMDAT of the same 8 instructions (no difference outside its two relocations, ??0CCodaObject@@QAE@XZ and
//   ??_7CSalBaseVoice@@6B@). The vftable it stores, 0x012B5C10, has the landed CSalBaseVoice members in its slots (Create 0x00C596E0,
//   PlayBuffer 0x00C59720, Resume, ReleaseEnvelopes, EAXSet / EAXGet, InitPlay, SetPlayBuffer). No PDB set names it. Was the
//   descriptive stand-in ??0CCodaVoice@@QAE@XZ (sweep1).
// This translation unit also emits the inline constructor and the implicit destructors of the base class CSalVoice, as retail's and the SDK's object do (F-NFB25-1,
//   R-NFB25-3): ??0CSalVoice@@QAE@XZ (retail 0x00C596A0), ??1CSalVoice@@UAE@XZ (0x00C3E4B0), ??_GCSalVoice@@UAEPAXI@Z (0x00C596C0) and
//   ??_7CSalVoice@@6B@ (0x012B8F78); rows 0x00C596A0 / 0x00C3E4B0 / 0x00C596C0 are this TU. It also emits the pick-any
//   ??_GCSalBaseVoice@@UAEPAXI@Z (retail 0x00C3F470, a row of the destructor TU 0x00C3F3D0) and ??_7CSalBaseVoice@@6B@.
// Flags: /EHsc, as the rest of the retail voice unit (without it ??_GCSalVoice inlines the implicit ~CSalVoice; retail 0x00C596C0 calls
//   0x00C3E4B0).
// Model: engine/CSalBaseVoice.h (shared header; opt-ins below).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALVOICE_INLINE_CTOR
#include "engine/CSalBaseVoice.h"

CSalBaseVoice::CSalBaseVoice()
{
    m_ffParams = 0x80000000;
}
