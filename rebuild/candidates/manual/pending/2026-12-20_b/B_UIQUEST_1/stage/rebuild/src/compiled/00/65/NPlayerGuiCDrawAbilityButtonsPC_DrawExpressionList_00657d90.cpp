// NPlayerGui::CDrawAbilityButtonsPC::DrawExpressionList(const CEnginePrimitivePrepareInfo&, float) -- draw the hero's expression grid: for a live hero with the expression component, scale by 0.75, fetch the expression list, and starting at the row after the scroll row draw every row that holds at least one expression, then wrap round to the rows before the scroll row, numbering the drawn rows consecutively
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00657D90, length 653 bytes (`ret 8`).
// Callees: GetPlayer 0x00643D7C, CPlayer::PeekPControlledCreature 0x00487DD0, slot-offset fill 0x00657BA0 (same-TU stand-in body below),
//   LowerBound 0x004365B0 (const), CTCInventoryAbilities::GetPrioritisedExpressionDefs 0x005EED8C, DrawExpressionButton (virtual slot 9, 0x00658020),
//   CRT free 0x00BFEA14.
// Layout: as DrawExpressionButton 0x00658020 (Columns +0x28; hero component bits +0x20, map +0x44, life flags +0x91); the
//   expressions component scroll index +0x1b8. Modelled locally.
// Grade note: matched by advisor A3. The slot-offset fill is a same-TU noinline stand-in that reads Start/Finish/End before writing,
//   so the vector stops escaping and _M_start stays in ebp (rematerialised from the vector) as in retail; `long row = firstRow;` is
//   declared before `long drawn = firstRow - 1;`; the wrap-round scan runs on its own counter.
// Leaf: ?DrawExpressionList@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z
// P4A_R11B2: the self is the protected virtual override at vftable 0x0125A7D8 slot 7 (Ego_r + FableWin
//   ?DrawExpressionList@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z; anchor the base body 0x006571B4
//   ?DrawExpressionList@CDrawAbilityButtons@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z): placeholder v07 becomes the declaration,
//   and the slot-9 DrawExpressionButton call (virtual, no symbol) passes the same const reference.
// Naming wave 31 (family dgp): GetPlayer is the non-const NPlayerGui::CDrawBase member ?GetPlayer@CDrawBase@NPlayerGui@@QAEAAVCPlayer@@XZ 0x00643D7C
//   (Ego_r.pdb / FableWin.pdb; returns CPlayer&), on a CDrawBase base of the local CDrawAbilityButtonsPC; was the invented
//   ?GetPlayer@CDrawAbilityButtonsPC@NPlayerGui@@QAEPAVCPlayer@@XZ
// TU: this function is one of the functions of the row 0x00657BA0 unit, included below with no code of its own (Option S thin row).
#include "../src/compiled/00/65/NPlayerGuiCDrawAbilityButtonsPC_GetExpressionPositionMapping_00657ba0.cpp"
