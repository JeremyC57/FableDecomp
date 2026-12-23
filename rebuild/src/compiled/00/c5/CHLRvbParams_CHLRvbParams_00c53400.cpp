// CHLRvbParams::CHLRvbParams() -- empty: returns this
// Leaf: ??0CHLRvbParams@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C53400, 3 bytes: mov eax,ecx ; ret. No call reaches it: the constructor of CSalSwReverb 0x00C54090 and
//   CFloatReverbEngine::Create 0x00C6B050 have it expanded to nothing, so this is the linker's copy of an inline constructor.
// Name: GameCODA SDK 2.10 symbol (one source, descriptive line).
// Form: written out in the class (`CHLRvbParams() {}`, engine/CHLRvbParams.h, FABLE_RETAIL_CHLRVBPARAMS_INLINE_CTOR). The unit of the constructor 0x00C54090
//   emits it; it is included below with no code of its own (Option S).
#include "../src/compiled/00/c5/unattributed_CAIStateGroupBase00c54090_00c54090.cpp"
