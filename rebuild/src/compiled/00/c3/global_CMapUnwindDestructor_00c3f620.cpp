// CSalSwVoice::~CSalSwVoice() -- the GameCODA software voice's implicit destructor: a tail jump to ~CSalSwBaseVoice
// Leaf: ??1CSalSwVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F620, 5 bytes: jmp ??1CSalSwBaseVoice@@UAE@XZ (0x00C3F490).
// Retail references: the call in the deleting destructor 0x00C3F643 (slot 0 of the vftable 0x012B5CD0 that the constructor 0x00C3F600
//   stores) and the `jmp` of the base-subobject unwind funclets 0x01215220, 0x01216160 (~CSalSw3DVoice 0x00C55130) and 0x012161F0.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). CSalSwVoice is the class between CSalSwBaseVoice and the 2D / 3D
//   voices (engine/CSalSwVoice.h; SDK 2.10 SalPlatform.obj defines ??0CSalSwVoice@@QAE@XZ, byte-identical to retail 0x00C3F600,
//   F-NFB25-3). It declares no destructor (FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR): VC7.1 emits the implicit one out of line where a
//   derived destructor's unwind needs it, and the copy this row's TU emits is retail's 5 bytes. The SDK release objects (no C++ EH)
//   carry no ??1CSalSwVoice COMDAT, hence not one-source. No PDB set names it. Was the stand-in forwarder _Forward.
// An implicit member has no source of its own: it is produced by the translation unit of ??1CSalSw3DVoice 0x00C55130, included below.
#include "../src/compiled/00/c5/CLandscapeBackgroundTreeNode_CLandscapeBackgroundTreeNode_00c55130.cpp"
