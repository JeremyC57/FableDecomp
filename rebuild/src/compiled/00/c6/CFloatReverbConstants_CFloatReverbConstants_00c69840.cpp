// CFloatReverbConstants::CFloatReverbConstants() -- 48000 samples per second, two outputs, four sizes 0 (the constructor of CReverbConstants), then the class table
// Leaf: ??0CFloatReverbConstants@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C69840, 37 bytes, thiscall, returns `this`; stores the vftable 0x012B9584. The four short reverb lengths (+0x1C) stay unset.
//   No call reaches it: 0x00C6A650 and 0x00C6AFC0 have it expanded, so this is the linker's copy of an inline constructor.
// Name: GameCODA SDK 2.10 CODAApi.lib FloatReverbDspEngine.obj has the symbol, with the same bytes (one source, descriptive line).
// Form: written out in the class (engine/CFloatReverbConstants.h, FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS). The unit of the constructor 0x00C6A650 emits it;
//   it is included below with no code of its own (Option S).
#include "../src/compiled/00/c6/CReverbProcessor_CReverbProcessor_00c6a650.cpp"
