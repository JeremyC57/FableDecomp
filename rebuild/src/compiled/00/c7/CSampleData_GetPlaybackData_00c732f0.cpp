// CSalOpenALBuffer::GetStereoID(unsigned int& ruiID) -- the buffer's stereo AL name: the source buffer when it is stereo, else the
//   duplicated copy (built on first use by MakeStereoBuffer, whose result is returned)
// Leaf: ?GetStereoID@CSalOpenALBuffer@@QAEHAAI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C732F0, 57 bytes, thiscall `ret 4`. Callee: ?MakeStereoBuffer@CSalOpenALBuffer 0x00C4DE00
//   (0x00C73317). No retail caller: ?GetBufferID@CSalOpenAL2DVoice 0x00C73340, the next function, expands it in line.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL2DVoice.obj ?GetStereoID@CSalOpenALBuffer@@QAEHAAI@Z: a 57-byte COMDAT
//   of the same 22 instructions (sdkcmp2: 0 structural, 0 layout differences), emitted there beside ?GetBufferID@CSalOpenAL2DVoice exactly
//   as retail lays the two out. engine/CSalOpenALBuffer.h already declared the member. No PDB set names it. Was the libpk-style stand-in
//   ?GetPlaybackData@CSampleData@@QAEJPAPAX@Z (NFB28 run oal2d_gb).
// An inline member has no out-of-line source of its own: the COMDAT is emitted by the translation unit of ?GetBufferID@CSalOpenAL2DVoice
//   0x00C73340 (the only user of the inline body), included below.
#include "../src/compiled/00/c7/CAudioDeviceOpenAL_GetSampleData_00c73340.cpp"
