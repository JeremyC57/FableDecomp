// NPlayerGui::CDrawMeleeActionButtonEffects::Draw(const CEnginePrimitivePrepareInfo& info) -- the melee action button's flourish: unless the special ability buttons show (then the flourish effect is dropped), while a flash or the combo loading icon is running and a flourish effect is set, mark the drawer as drawing, create the 2D flourish emitter once at the bottom-right anchored effect position and keep it in Effects[0], and while the emitter lives draw the flourish graphic sprite at that anchored position plus the graphic offset; with no flourish effect the emitters are cleared
// Leaf: ?Draw@CDrawMeleeActionButtonEffects@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00646580, 393 bytes, thiscall `ret 4`; ebp frame (`sub esp,94h`) closed with `leave`.
// Pragmas: `#pragma optimize("s", on)`, that of the unit's file.
// Identity: FableWin.pdb ?Draw@CDrawMeleeActionButtonEffects@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (public, non-virtual);
//   the CPlayerGui draw loop calls it on PDrawMeleeActionButtonEffects (+0x220) with the prepare info (0x00439769).
// Callees: CPlayerGui::PeekGuiDef 0x00438570 (static __fastcall), CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   NPlayerGui::GFAnchorToBottomRight(const C2DVector&) 0x00643D0C (__fastcall, hidden result), CRightHandedSet(const C3DVector&,
//   const C3DVector&) 0x00487050, NParticleEngine::GetParticleEmitterManager() 0x00AEAAF0 (FableWin.pdb, __fastcall, by reference),
//   CParticleEmitterManager::Create2DEmitter(long, const C2DVector&, EEngine2DLayer, bool, const CRightHandedSet&) 0x00AEB790,
//   CIntelligentPointer<CParticleEmitter>(CParticleEmitter*) 0x00655318 / operator= 0x0065533C, ~CBaseIntelligentPointer 0x00A01C10,
//   CDrawBase::ScaleAlpha(unsigned char) const 0x00643D5D (Ego_r.pdb ?ScaleAlpha@CDrawBase@NPlayerGui@@QBEEE@Z), the 16-parameter
//   CEnginePrimitive2DSprite position constructor 0x00493AC2, CIEngine::SetPersistentPrimitive (virtual slot 23, +0x5C; CEngine
//   0x00B23BC0) on info.Engine (+0x34), CDrawBase::ClearEffects(vector&) 0x006445BA (static __fastcall).
// Layout (retail offsets): CDrawBase PlayerGui +4, Drawing +0x18, PrimitiveHandles +0x1c (shared header); this class (no shared
//   header; Ego_r.pdb member names, PDB offsets less the STLport vector sizes): Effects +0x28, FlashTimer +0x34,
//   ComboLoadingIconTimer +0x38, FlourishCounter +0x3c, FlourishEffect +0x40 (PMeleeAbilityDef +0x44 follows, not used here);
//   CPlayerGui ShowSpecialAbilityButtons +0x250; CPlayerGuiDef AbilityButtonFlourishEffectPos +0x788, AbilityButtonFlourishGraphic
//   +0x790, AbilityButtonFlourishGraphicOffset +0x794.
// Shape:
//   * `if (!show) { ... } else FlourishEffect = 0;` -- retail puts the reset arm last (0x006466F2) and falls into the final test.
//   * The constant 0 lives in ebx for the whole function (cmp [..],ebx / push ebx).
//   * Emitter arm: the anchored position is a named local built before the emitter expression (GFAnchorToBottomRight is called
//     before the two C3DVector temporaries are stored); the expression itself is the landed DrawEffects 0x006451DD idiom.
//   * Sprite arm: the anchored position is a named local ([ebp-8], read in place), the sum `offset + anchored` (operand order: retail
//     loads the anchored component and adds the def's, `fld [ebp-8] ; fadd [eax]`) is kept in the x87 registers across the two uv
//     temporaries and stored into the sprite's by-reference position temporary ([ebp-10h]) only just before ScaleAlpha is called
//     (`fld st(1) ; fstp ; fst ; fstp st(0) ; fstp st(0)`): the position argument is a C2DVector copy of the named sum, as in the
//     landed DrawButton 0x00645099 (`C2DVector(position)`). INFERENCE: the copy's exact source spelling is not proven (an inline
//     pass-through returning C2DVector by value would give the same bytes); the behaviour is identical either way.
//   * GFAnchorToBottomRight's real body (landed row 0x00643D0C, defined earlier in this retail source file) is in the TU, out of
//     line (`#pragma auto_inline(off)`): with the body visible VC7.1 knows the callee does not keep the result pointer, so the
//     anchored local's frame slot is free after its last read and the second uv temporary reuses it ([ebp-8], 0x00646674). With a
//     bare declaration that temporary gets its own slot ([ebp-24h]) -- the only residue of the declaration-only spelling.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z (home 0x004118C0), a size-mode copy of the unit that nothing calls; the landed 0x00651B04 emits the same one.
// Pick-any: ?size@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QBEIXZ (home 0x0043CAC0), the same case.
// Unit: one file with GFAnchorToBottomRight 0x00643D0C, DrawButton 0x00645099, CDrawMeleeActionButtonEffects::Draw 0x00646580, DrawAbilityButton 0x0064AE80 and Draw 0x00651B04
//   (player_gui_draw_modules.obj in Ego_r.pdb); this row compiles that file.
#include "../src/compiled/00/65/NPlayerGuiCDrawAbilityButtons_Draw_00651b04.cpp"
