# Agent T1B11 notes (2026-12-08)

## Count
1 row graded: 1 matched (strict headers + strict leaf, RELOCATION_MATCH + test PASS), 0 held.
- b1: 0x00E06440 NScript::CQ_TraderEscortScript::WatchForMissionRules (new, 4596 B). No header change, no pragma, no flags.

## Recipes
- Tools: $A/t2 = T1B10's t2 retargeted to $W=wt_T1B2 and prefix T1B11_ (vrun.sh / cmp.sh / cseq.py / pkproof.sh / grade.sh).
- Cut-scene movie dtor split (0x00E06440): retail expands ~MovieBase at the intro (calling ~CCountedPointer<MovieBase> 0x006E7AB0) and calls
  0x006E7B60 / 0x006E7B80 in the loop's cut-scene. The generic inline ~CCountedPointer makes ~MovieBase too big to expand anywhere; declaring
  it only (FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50) expands it, and the generated FOR guard on the main loop moves the loop site to the
  call. The declared-only dtor also fixed 60+ frame-slot pairs in the intro block at once (slot order follows the inline expansion).
- `while (Game->IsRegionLoaded(x))` gives `mov bl,al`; retail's `test al,al ; setne bl` is `!= false` (also `!!x`).
- Explicit Pause(true)/Pause(false) -> CWideScreenMagicPauseEntities: the RAII object keeps Game in esi as retail.
- STLP_MAP_DTOR_DECL_ONLY + STLP_TREE_DTOR_DECL_ONLY drop the clear 0x00CD3699 NEQ copy with the leaf unchanged.

## Coordinator notice (2026-12-08)
Account B's opt-in FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_GUARDTOPOSH (engine/CQ_BowerstoneTownLifeIntroScript.h, main after
618b3525d0): no row of mine includes that header; ppcheck (main checkout v $W) same for b1. Overlay $A/HEADERS empty.

## New header macros
None.
