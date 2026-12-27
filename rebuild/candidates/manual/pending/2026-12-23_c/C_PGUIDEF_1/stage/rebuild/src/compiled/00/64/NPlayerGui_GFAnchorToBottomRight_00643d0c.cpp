// NPlayerGui::GFAnchorToBottomRight(const C2DVector& pos) -- a 640x480 GUI position anchored to the bottom-right corner of the real render target
// Leaf: ?GFAnchorToBottomRight@NPlayerGui@@YI?AVC2DVector@@ABV2@@Z
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00643D0C, 81 bytes, plain `ret` (__fastcall: hidden C2DVector result in ecx,
// pos in edx). Size-optimised NPlayerGui TU (`leave` epilogue).
// Identity: Ego_r.pdb `?GFAnchorToBottomRight@NPlayerGui@@YI?AVC2DVector@@ABV2@@Z`.
// Callees: CDisplayManager::GetRenderTargetDimensions() 0x009BEDC0 twice (one per coordinate) on the display manager
// 0x013B8390. Floats 640.0f (0x01238168) and 480.0f (0x01238874).
// Shape: C2DVector(width + pos.X - 640, height + pos.Y - 480); right to left, so Y (and its dimensions call) comes first and
// is parked in a frame word across the second call.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z (home 0x004118C0), a size-mode copy of the unit that nothing calls; the landed 0x00651B04 emits the same one.
// Pick-any: ?size@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QBEIXZ (home 0x0043CAC0), the same case.
// Unit: one file with GFAnchorToBottomRight 0x00643D0C, DrawButton 0x00645099, CDrawMeleeActionButtonEffects::Draw 0x00646580, DrawAbilityButton 0x0064AE80 and Draw 0x00651B04
//   (player_gui_draw_modules.obj in Ego_r.pdb); this row compiles that file.
#include "../src/compiled/00/65/NPlayerGuiCDrawAbilityButtons_Draw_00651b04.cpp"
