// CTCTavernTable::GetSeatState(long index) -- is the seat used: the seat's byte in SeatsCurrentlyUsed, false past the end
// Leaf: ?GetSeatState@CTCTavernTable@@QAE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B8570, 30 bytes, `ret 4`. No callees.
// Identity: Ego_r.pdb (0x007B7690) and FableWin.pdb (0x026F0760); the callers 0x00967250 and 0x0096CFC0 pass the tavern-table component. The
//   catalogue's "CTCInventoryBase::GetSelectedCategory" is a wrong label.
// Layout: engine/CTCTavernTable.h, SeatsCurrentlyUsed +0x34 (vector<bool>, one byte per seat in retail).
// TU: tc_tavern_table.obj holds this function and CTCTavernTable::GetServingPoint 0x007B8CC0, which expands it. This row is an Option S thin row of the
//   unit 0x007B8CC0, which defines the function as an ordinary member before its user. Included below with no code of its own.
#include "../src/compiled/00/7b/CTCTavernTable_GetServingPoint_007b8cc0.cpp"
