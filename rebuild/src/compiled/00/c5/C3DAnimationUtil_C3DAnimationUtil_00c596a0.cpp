// CSalVoice::CSalVoice() -- the GameCODA voice interface's constructor: CCodaObject(), then the CSalVoice vftable
// Leaf: ??0CSalVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C596A0, 18 bytes, thiscall, returns `this`. No retail caller: ??0CSalBaseVoice
//   0x00C59BA0 inlines it (it calls ??0CCodaObject 0x00C4CF20 directly).
// Retail bytes:  push esi ; mov esi,ecx ; call ??0CCodaObject ; mov dword ptr [esi],offset ??_7CSalVoice@@6B@ (0x012B8F78) ; mov eax,esi ; pop esi ; ret
// Name: best-evidence, one-source:gamecoda-sdk (F-NFB24-6, R-NFB24-5). GameCODA SDK 2.10 CODAApi.lib Release SalBaseVoice.obj defines
//   ??0CSalVoice@@QAE@XZ as an 18-byte COMDAT of the same 7 instructions (no difference outside its two relocations, ??0CCodaObject@@QAE@XZ and
//   ??_7CSalVoice@@6B@), placed like retail's right before ?Create@CSalBaseVoice (0x00C596E0). The vftable it stores, 0x012B8F78, is the
//   CSalVoice table: slot 0 0x00C596C0 (??_GCSalVoice), __purecall in slots 1-3 and 7-16, the three bool getters 0x00C3F430 / 0x00C3F440 /
//   0x00C3F450 in slots 4-6. No PDB set names it. Was the propagated ??0C3DAnimationUtil@@QAE@XZ (T3 nf370).
// This translation unit also emits the class's implicit members, as retail's and the SDK's do: ??1CSalVoice@@UAE@XZ (retail 0x00C3E4B0),
//   ??_GCSalVoice@@UAEPAXI@Z (retail 0x00C596C0) and ??_7CSalVoice@@6B@ (0x012B8F78). Rows 0x00C3E4B0 and 0x00C596C0 are this TU.
// Form (debt D-NFB25-1): in retail the constructor is implicit too; its out-of-line copy comes from the TU of ??0CSalBaseVoice 0x00C59BA0.
//   Until that row is respelt (the held ctor unit) this row defines it through the opt-in FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR.
// Flags: /EHsc, as the rest of the retail voice unit (measured: without it VC7.1 inlines the implicit destructor into ??_GCSalVoice and emits
//   no ??1CSalVoice; with it ??_GCSalVoice calls the out-of-line ??1CSalVoice, as retail 0x00C596C0 calls 0x00C3E4B0).
// Model: engine/CSalVoice.h (shared header; opt-ins FABLE_RETAIL_CSALVOICE_PURE_SLOTS / _IMPLICIT_DTOR / _OUTOFLINE_CTOR).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalVoice.h"

CSalVoice::CSalVoice()
{
}
