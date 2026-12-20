// CCodaSource::CanPlayRemote() -- whether a remote buffer can play on the source: false when its current voice (+0x50) is a software
//   voice, else whether the hardware 2D or 3D voice caps cover every caps bit of the source (+0x0C)
// Leaf: ?CanPlayRemote@CCodaSource@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C43530, 61 bytes (+ int3 padding), thiscall, plain `ret`, returns bool.
// Names (CX1 CX1_CODASNP_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj
//   ?CanPlayRemote@CCodaSource@@AAE_NXZ (nodup, 61 bytes; only the vtable slot offsets differ). No call or pointer reference in the image:
//   retail's out-of-line copy of a strong member that CanPlayBuffer expands. Was ?CanUseHardwareVoice@CAudioObject@@QAE_NXZ.
// Option S include row (main's ruling (a) on CX1_CODASNP_1; "Home linkage follows where retail put the body"): the SDK body is strong in
//   CodaSource.cpp, so it is defined once, in the CanPlayBuffer unit 0x00C43D30 (which needs it in the same unit to expand it); this row
//   compiles that unit and grades its CanPlayRemote COMDAT, with no code of its own.
#include "../src/compiled/00/c4/CAudioObject_CanUseBuffer_00c43d30.cpp"
