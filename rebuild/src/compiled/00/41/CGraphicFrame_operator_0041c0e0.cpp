// CGraphicFrame::operator=(const CGraphicFrame&) -- drop the reference to the old frame data (the last one deletes it), then share the data of the other frame
// Leaf: ??4CGraphicFrame@@QAEABV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C0E0, 106 bytes, thiscall, returns this, `ret 4`; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb; the returned reference is const there. No test for the same frame, as in Fable.exe.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0041C090; it has no code of its own.
#include "../src/compiled/00/41/CGraphicFrameData_Release_0041c090.cpp"
