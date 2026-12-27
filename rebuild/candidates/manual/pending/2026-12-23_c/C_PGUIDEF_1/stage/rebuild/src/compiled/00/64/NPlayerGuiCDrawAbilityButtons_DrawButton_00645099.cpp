// NPlayerGui::CDrawAbilityButtons::DrawButton(const CEnginePrimitivePrepareInfo& info, const C2DVector& position, float alpha, long index, long graphic, bool special, EEngine2DLayer layer) -- draw one ability button sprite into the primary or the special handle table: a negative alpha draws unscaled (fixed 160 buttonAlpha byte), the GUI alpha byte is forced to 255 while the special buttons show, and the sprite's alpha is the GUI-scaled buttonAlpha byte
// Grade: RELOCATION_MATCH (324v324)
// Leaf: ?DrawButton@CDrawAbilityButtons@NPlayerGui@@IAEXABVCEnginePrimitivePrepareInfo@@ABVC2DVector@@MJJ_NW4EEngine2DLayer@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00645099, length 324 bytes (frame pointer), `ret 0x1c`.
// Name: Ego_r.pdb ?DrawButton@CDrawAbilityButtons@NPlayerGui@@IAEXABVCEnginePrimitivePrepareInfo@@ABVC2DVector@@MJJ_NW4EEngine2DLayer@@@Z
//   (protected; 7 parameters = retail `ret 1Ch`; [ebp+1Ch] is tested as the bool, [ebp+20h] pushed as the sprite layer).
// Callees: CPlayerGui::PeekGuiDef @ 0x00438570 (static `__fastcall`, result unused), __ftol2 @ 0x00BFEA70,
//   CDrawBase::ScaleAlpha(unsigned char) const @ 0x00643D5D (Ego_r ?ScaleAlpha@CDrawBase@NPlayerGui@@QBEEE@Z; body: byte * PlayerGui->Alpha
//   through __ftol2, `ret 4`; landed under the propagated GetFadedAlpha spellings -> NAME_FIXES), the 2D sprite constructor @ 0x00493AC2
//   (Ego_r ??0CEnginePrimitive2DSprite@@QAE@_KABVC2DVector@@W4EEngine2DLayer@@KKW4EEnginePrimitiveBlendMode@@W4EEngineInterpolationSet@@MMEEEEK11@Z),
//   CIEngine::SetPersistentPrimitive, virtual slot 23 (+0x5C; engine/CIEngine.h, CEngine 0x00B23BC0 ?SetPersistentPrimitive@CEngine@@). Float pool: 0.0f @ 0x0122DEDC, 255.0f @ 0x01230014, 160.0f @ 0x0125A29C.
// Layout (retail offsets): CDrawBase PlayerGui +4, PrimitiveHandles +0x1c (STLport vector, 8-byte CEnginePrimitiveHandle);
//   CDrawAbilityButtons SpecialPrimitiveHandles +0x3c; CPlayerGui ShowSpecialAbilityButtons +0x250, Alpha +0x2a0 (engine/CPlayerGui.h:
//   PDB +0x258 / +0x2b4, the STLport vectors are 4 bytes smaller); CEnginePrimitivePrepareInfo Engine +0x34.
// Name-fix pass (2026-11-12): the local CEnginePrimitiveRenderer / Renderer / AddPrimitive stand-ins (and the local C2DVector,
//   CPlayerGui, sprite, handle and CDrawBase models) replaced by the shared headers, the 0x00646580 header set; the GUI alpha byte is
//   CPlayerGui::GetAlpha() (FableWin.pdb, inline).
// Shape: the sprite position is a by-reference C2DVector temporary copied from `position` while the arguments are evaluated;
//   the two uv vectors are temporaries; `(unsigned char)(long)buttonAlpha` feeds ScaleAlpha.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z (home 0x004118C0), a size-mode copy of the unit that nothing calls; the landed 0x00651B04 emits the same one.
// Pick-any: ?size@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QBEIXZ (home 0x0043CAC0), the same case.
// Unit: one file with GFAnchorToBottomRight 0x00643D0C, DrawButton 0x00645099, CDrawMeleeActionButtonEffects::Draw 0x00646580, DrawAbilityButton 0x0064AE80 and Draw 0x00651B04
//   (player_gui_draw_modules.obj in Ego_r.pdb); this row compiles that file.
#include "../src/compiled/00/65/NPlayerGuiCDrawAbilityButtons_Draw_00651b04.cpp"
