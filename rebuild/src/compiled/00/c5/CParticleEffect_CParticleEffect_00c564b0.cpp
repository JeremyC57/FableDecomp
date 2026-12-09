// CSalOpenALVoice::~CSalOpenALVoice() -- the implicit destructor of the OpenAL voice, 5 bytes: jmp ??1CSalBaseVoice (0x00C3F3D0)
// Leaf: ??1CSalOpenALVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C564B0, 5 bytes. Only retail reference: the call in ??_GCSalOpenALVoice 0x00C72913.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The destructor the deleting destructor in slot 0 of the
//   CSalOpenALVoice vftable 0x012BEE40 calls; the SDK release objects carry no out-of-line ??1CSalOpenALVoice. The VC7.1 /EHsc
//   translation unit of ??0CSalOpenALVoice emits it byte-equal (R-NFB26-2: an implicit derived destructor). No PDB set names it.
//   Was the stand-in extern "C" _Forward (NFB27 run oal).
// An implicit member has no source of its own: it is produced by the translation unit of ??0CSalOpenALVoice 0x00C72600, included below.
#include "../src/compiled/00/c7/C3DAnimationUtil_C3DAnimationUtil_00c72600.cpp"
