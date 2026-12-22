// CTCHeroAttachableAppearanceModifiers::CModifierGraphic * std::__copy<CTCHeroAttachableAppearanceModifiers::CModifierGraphic *, CTCHeroAttachableAppearanceModifiers::CModifierGra... -- assign [first, last) of hero appearance modifier graphics onto result (counted def pointer + two words), return the advanced result
//   Was the stand-in label: _global::Copy_ModifierGraphic_00708c20(const CModifierGraphic* first, const CModifierGraphic* last, CModifierGraphic* result, const random_access_iterator_tag&, int*) ...
// Leaf: ??$__copy@PAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@PAV12@H@std@@YIPAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00708C20, length 107 bytes (`ret 0Ch`).
// Identity: `__copy<CTCHeroAttachableAppearanceModifiers::CModifierGraphic*>` -- the catalog element is right (12 bytes in
//   Ego_r.pdb: CDefPointer<const CTextureReplacementDef> +0, BankIndex +4, RenderSizeX +8), the `_Move` name is the
//   Dinkumware spelling of this SGI copy. Callers: CTCHeroAttachableAppearanceModifiers::UpdateGraphics 0x007070D0 and three
//   vector helpers of the TU.
// TU: VC7.1 emits ??$__copy@PAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@PAV12@H@std@@YIPAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z as a pick-any COMDAT in the landed row 0x007070D0 (CTCHeroAttachableAppearanceModifiers_UpdateGraphics_007070d0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/70/CTCHeroAttachableAppearanceModifiers_UpdateGraphics_007070d0.cpp"
