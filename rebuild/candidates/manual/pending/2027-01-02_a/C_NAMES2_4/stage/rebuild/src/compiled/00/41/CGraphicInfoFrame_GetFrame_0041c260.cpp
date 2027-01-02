// CGraphicInfoFrame::GetFrame(CGraphicFrame&, unsigned long mipmap_level, unsigned long flags) const -- hand out one frame of a bank graphic at a level: with the data loaded, touch its textures once in each frame of the
//   bank, give the frame when its level is fine enough, else begin to load (and still give it, unless flag 0x10 is set and a file is being read); without data make them first, unless flag 4 is set. Then only flag 1 and a
//   forced load give a frame.
// Leaf: ?GetFrame@CGraphicInfoFrame@@QBE_NAAVCGraphicFrame@@KK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C260, 567 bytes, thiscall, `ret 0Ch`; no caller and no stored address in Fable.exe: every user expands it, as CGraphicInfo::GetFrame 0x009FF8D0 does.
// Name: FableWin.pdb, const; an inline function of lib_graphic_data_bank.hpp, lines 718 to 763. The body is in engine/CGraphicInfo.h.
// Callees: CResource::ListRemove 0x009FBFB0, ListInsert 0x009FBF90, CGraphicInfoFrame::CFrameData::BeginLoading 0x009FDE80, its constructor 0x009FE380, CGraphicFrameData::Uninitialise 0x009FCBA0,
//   CGraphicInfoFrame::InternalGetFrameForcedLoading 0x009FF6B0, operator new 0x00BFEA1A, operator delete 0x00BFE9BC.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0041C090; it has no code of its own.
#include "../src/compiled/00/41/CGraphicFrameData_Release_0041c090.cpp"
