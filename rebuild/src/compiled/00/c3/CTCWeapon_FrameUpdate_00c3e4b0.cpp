// CSalVoice::~CSalVoice() -- the GameCODA voice interface's implicit destructor: a tail jump to ~CCodaObject
// Leaf: ??1CSalVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E4B0, 5 bytes: jmp ??1CCodaObject@@UAE@XZ (0x00C4CF40).
// Retail references: the call in ??_GCSalVoice 0x00C596C0 (slot 0 of the CSalVoice vftable 0x012B8F78) and the jmp of the unwind
//   funclet 0x012151E0 (base-subobject cleanup of the CSalBaseVoice destructor 0x00C3F3D0).
// Name: best-evidence, one-source:gamecoda-sdk. CSalVoice declares no destructor (engine/CSalVoice.h, FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR);
//   VC7.1 emits the implicit one out of line with the class's vftable, and GameCODA SDK 2.10 CODAApi.lib Release SalBaseVoice.obj carries
//   the same 5-byte COMDAT ??1CSalVoice@@UAE@XZ (jmp ??1CCodaObject@@UAE@XZ). No PDB set names it. Was the stand-in _Forward.
// An implicit member has no source of its own: it is produced by the translation unit of ??0CSalVoice 0x00C596A0, included below.
#include "../src/compiled/00/c5/C3DAnimationUtil_C3DAnimationUtil_00c596a0.cpp"
