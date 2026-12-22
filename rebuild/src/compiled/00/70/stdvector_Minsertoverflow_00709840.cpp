// void std::vector<CTCHeroAttachableAppearanceModifiers::CModifierGraphic, std::allocator<CTCHeroAttachableAppearanceModifiers::CModifierGraphic>>::_M_insert_overflow(CTCHeroAttac... -- grow the hero appearance modifier-graphic vector and insert fill_len copies of x
//   Was the stand-in label: std::vector::_M_insert_overflow(CModifierGraphic* position, const CModifierGraphic& x, const __false_type&, unsigned int fill_len, bool atend) -- grow the hero appeara...
// Leaf: ?_M_insert_overflow@?$vector@VCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@IAEXPAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00709840, 239 bytes, `ret 0x14`.
// Label correction: catalog "Vector_Reallocate_CNavigationPosition" -> STLport 4.x
//   vector<CTCHeroAttachableAppearanceModifiers::CModifierGraphic>::_M_insert_overflow (the callers of the landed
//   __uninitialized_copy 0x00708B60 / __uninitialized_fill_n 0x00708BA0 name the element; 12 bytes: the 0x2AAAAAAB /
//   `sar edx,1` divide).
// Element: Ego_r.pdb CModifierGraphic = CDefPointer<const CTextureReplacementDef> +0 (user copy ctor: copy, null test,
//   `inc [obj+4]`), BankIndex +4, RenderSizeX +8.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x00708B60, __uninitialized_fill_n 0x00708BA0,
//   __destroy_aux 0x00709350.
// TU: VC7.1 emits ?_M_insert_overflow@?$vector@VCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@IAEXPAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@ABV34@ABU__false_type@2@I_N@Z as a pick-any COMDAT in the landed row 0x007070D0 (CTCHeroAttachableAppearanceModifiers_UpdateGraphics_007070d0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/70/CTCHeroAttachableAppearanceModifiers_UpdateGraphics_007070d0.cpp"
