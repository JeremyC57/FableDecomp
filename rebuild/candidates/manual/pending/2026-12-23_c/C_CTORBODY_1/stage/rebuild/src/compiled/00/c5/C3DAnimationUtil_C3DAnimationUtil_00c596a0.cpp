// CSalVoice::CSalVoice() -- the GameCODA voice interface's constructor, empty in the source: CCodaObject(), then the CSalVoice vftable
// Leaf: ??0CSalVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C596A0, 18 bytes, thiscall, returns `this`. No retail caller: ??0CSalBaseVoice
//   0x00C59BA0 inlines it (it calls ??0CCodaObject 0x00C4CF20 directly).
// Retail bytes:  push esi ; mov esi,ecx ; call ??0CCodaObject ; mov dword ptr [esi],offset ??_7CSalVoice@@6B@ (0x012B8F78) ; mov eax,esi ; pop esi ; ret
// Name: best-evidence, one-source:gamecoda-sdk (F-NFB24-6, R-NFB24-5; run nfb25 salvoice). GameCODA SDK 2.10 CODAApi.lib Release
//   SalBaseVoice.obj defines ??0CSalVoice@@QAE@XZ as an 18-byte COMDAT of the same 7 instructions. No PDB set names it.
// Form: The constructor is written out, empty and inline, behind FABLE_RETAIL_CSALVOICE_INLINE_CTOR (kit C_CTORBODY_1; the library's own record flags it as compiler-generated); 
//   the out-of-line copy comes from the translation unit of ??0CSalBaseVoice 0x00C59BA0 (as in retail and in the SDK object), included below. The opt-in
//   FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR this row used before is retired.
#include "../src/compiled/00/c5/CCodaVoice_CCodaVoice_00c59ba0.cpp"
