// NPlayerGui::CDrawQuickAccessIcons::DrawIcon(const CEnginePrimitivePrepareInfo& info, const C2DVector& position, float alpha, long index, long back,
//   long icon, bool special) -- draw one quick-access slot: the back sprite (layer 0x45, half alpha for the quick-access menu graphic) into handle 7,
//   then, when the fade is above 0.0001, the icon (layer 0x44) into the special or normal handle vector at the index.
// Leaf: ?DrawIcon@CDrawQuickAccessIcons@NPlayerGui@@AAEXABVCEnginePrimitivePrepareInfo@@ABVC2DVector@@MJJJ_N@Z
// Flags: /O1 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00645292, 477 bytes, `ret 1Ch`.
// Identity: Ego_r.pdb / FableWin.pdb ?DrawIcon@CDrawQuickAccessIcons@NPlayerGui@@AAEXABVCEnginePrimitivePrepareInfo@@ABVC2DVector@@MJJJ_N@Z (private,
//   AAE; the row's old self spelled it public QAE: T3 nf370). Draw 0x00652FA4 calls it at two sites.
// TU (Option S, wfm4 STAM): this function is compiled in Draw's translation unit, as retail did (Draw's frame needs its body visible), so it is
//   produced by the 0x00652FA4 source, included below with no code of its own (the nf251 / Option S thin-row pattern). Its bytes and 12
//   relocations equal the previous separate row's object; only the self spelling moves to the PDB's AAE.
#include "../src/compiled/00/65/NPlayerGuiCDrawQuickAccessIcons_Draw_00652fa4.cpp"
