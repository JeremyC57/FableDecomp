// NPlayerGui::GFAnchorToBottomLeft(const C2DVector& pos) -- a 640x480 GUI position anchored to the bottom-left corner of the real render target
//   (x kept, y moved by the render target height less 480).
// Leaf: ?GFAnchorToBottomLeft@NPlayerGui@@YI?AVC2DVector@@ABV2@@Z
// Flags: /O1 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00643CDA, 50 bytes, plain `ret` (__fastcall: hidden C2DVector result in ecx, pos in edx).
// Identity: Ego_r.pdb / FableWin.pdb ?GFAnchorToBottomLeft@NPlayerGui@@YI?AVC2DVector@@ABV2@@Z (engine/NPlayerGui_Graphics.h, FABLE_RETAIL_NPLAYERGUI_ANCHORS).
// TU (Option S, wfm4 STAM): Draw 0x00652FA4 needs this body visible in its translation unit (declared only, Draw's frame moves: 317 bytes off),
//   so the function is produced by the 0x00652FA4 source, included below with no code of its own (the nf251 / Option S thin-row pattern). Its
//   bytes and 3 relocations equal the previous separate row's object.
#include "../src/compiled/00/65/NPlayerGuiCDrawQuickAccessIcons_Draw_00652fa4.cpp"
