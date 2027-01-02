// CGraphicFrame::ReleaseData() -- drop the reference to the frame data (the last one deletes it) and clear the pointer
// Leaf: ?ReleaseData@CGraphicFrame@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C150, 94 bytes, thiscall; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb, private; called by ~CGraphicFrame there. ui_sprite.obj has ReleaseData and ~CGraphicFrame and no UnInitialise, the name this address had before; the three
//   have the same bytes. Order: with the members declared as in the PDB VC7.1 writes Release, operator=, ReleaseData, GetFrame, ~CGraphicFrame, the order of 0x0041C090, 0x0041C0E0,
//   0x0041C150, 0x0041C260, 0x0041C700; ReleaseData stands before ~CGraphicFrame in every form compiled. UnInitialise is 0x00A00B90, which ResetTexture 0x009FE440 calls.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0041C090; it has no code of its own.
#include "../src/compiled/00/41/CGraphicFrameData_Release_0041c090.cpp"
