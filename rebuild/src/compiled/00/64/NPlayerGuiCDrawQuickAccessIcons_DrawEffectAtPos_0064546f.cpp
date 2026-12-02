// NPlayerGui::CDrawQuickAccessIcons::DrawEffectAtPos(const C2DCoordI& pos, long effect, long index) -- keep the quick-access effect at the index
//   alive at the position: kill and recreate it when it moved, create it at the GUI def's effect offset when missing, kill and clear it at the
//   zero position.
// Leaf: ?DrawEffectAtPos@CDrawQuickAccessIcons@NPlayerGui@@AAEXABVC2DCoordI@@JJ@Z
// Flags: /O1 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064546F, 406 bytes, thiscall `ret 0Ch`; ebp frame closed with `leave`.
// Identity: Ego_r.pdb / FableWin.pdb ?DrawEffectAtPos@CDrawQuickAccessIcons@NPlayerGui@@AAEXABVC2DCoordI@@JJ@Z (private). Draw 0x00652FA4 calls it
//   at five sites.
// TU (Option S, wfm4 STAM): compiled in Draw's translation unit, as retail did (Draw's x87 order needs its body visible), so it is produced by
//   the 0x00652FA4 source, included below with no code of its own (the nf251 / Option S thin-row pattern). Its bytes and 21 relocations equal
//   the previous separate row's object.
#include "../src/compiled/00/65/NPlayerGuiCDrawQuickAccessIcons_Draw_00652fa4.cpp"
