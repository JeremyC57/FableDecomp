# Overlay for 0x00D886B0 (B13A run 1, 2026-12-09)
engine/CQ_HeroSoulsNostroScript.h = the CURRENT repo header (re-copied 2026-12-09; the run-15 in-class opt-in moved to ../hdr_old_run15/)
+ ONE add-only opt-in FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH (A holds an add-only claim on engine/CQ_*.h: the
coordinator clears it with A at landing):
- includes engine/CCountedPointer.h, engine/CScriptThing.h, engine/CEntityScriptBase.h under the opt-in only;
- nested class CGuardNearGraveyardPath : CEntityScriptBase, declarations only (the landed CBriarRose form of
  engine/CQ_HeroSoulsBriarScript.h): static Alloc 0x00D885E0 (FABLE_FASTCALL), virtual GetParentScript 0x00D88680, protected
  CQ_HeroSoulsNostroScript& ParentClass +0x14, CQ_SunnyvaleMasterData* PMasterData +0x18, private virtual Main 0x00D886B0;
- FABLE_STATIC_ASSERT(sizeof(...CGuardNearGraveyardPath) == 0x1c) under the opt-in, after the existing asserts (none moved).
Evidence: Ego_r.pdb CGuardNearGraveyardPath (28 bytes, ParentClass +0x14, PMasterData +0x18; struct_layouts_egor.tsv line 58116);
the landed Alloc 0x00D885E0 news 0x1c; FableWin.pdb LF_CLASS 0x12001 (fw_types.txt): ParentClass LF_MEMBER Type 0x12005 =
LF_POINTER mode = ref to CQ_HeroSoulsNostroScript, protected; PMasterData protected (struct_layouts_egor.tsv collapses the reference to `*`;
the landed Alloc / GetParentScript rows' local pointer model is theirs, not the header's); Ego_r / FableWin names ?<Name>@CGuardNearGraveyardPath@CQ_HeroSoulsNostroScript@NScript@@
(Main EAEXXZ = private virtual). Default branch token-identical to the repo header apart from pin_asserts.py's pinning: the three existing asserts read
FABLE_STATIC_ASSERT_AT(26/27/28, ...) (pinned 3; the new opt-in assert is new, not pinned).
