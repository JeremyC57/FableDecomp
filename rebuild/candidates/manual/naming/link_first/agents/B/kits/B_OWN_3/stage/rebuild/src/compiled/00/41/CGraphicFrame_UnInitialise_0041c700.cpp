// CGraphicFrame::ReleaseData() -- drop this frame's reference to its frame data, destroying the data at the last reference
// Leaf: ?ReleaseData@CGraphicFrame@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C700, 94 bytes, plain `ret`, no caller.
// Name (descriptive, unit order): FableWin.pdb ?ReleaseData@CGraphicFrame@@AAEXXZ (0x01D2D310), directly after ??1CGraphicFrame@@QAE@XZ (0x01D2D2F0), both in the sprite unit. Retail holds two equal bodies in
//   that unit that nothing calls, 0x0041C150 and 0x0041C700; only that order tells them apart. ?UnInitialise@CGraphicFrame@@QAEXXZ is 0x00A00B90.
// TU (2026-12-23): Option S, one compiland with 0x0041B550 CSprite::SetGraphicIndex of the same unit, whose object emits both members of
//   engine/CGraphicFrame.h; this row adds no code.
// Pick-any: ??1?$CCountedPointer@VCGraphicDataBank@@@@QAE@XZ, 53 bytes, is the copy of 0x0041B550 (same text; its home is 0x004194B5). Nothing in this object refers to it.
#include "../src/compiled/00/41/NUISystemCSprite_SetGraphicIndex_0041b550.cpp"
