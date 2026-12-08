# Agent T1B11 notes (2026-12-08)

## Count
3 rows attempted: 1 matched (strict headers + strict leaf, RELOCATION_MATCH + test PASS), 2 held (0x00D27D20 frame-slot residue; 0x00D109F0 movie-dtor inline split + frame; HELD.tsv).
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

- Inline ~CScriptThing split at the loop exit (0x00D27D20): retail expands the 10 locals' dtors at the pre-loop check + loop-foot check (one
  rotated loop-head check) and calls 0x004AA840 at every in-loop return. Shape: `for (;;) { do { if (IsActiveThreadTerminating()) return; } while (0); ... NewScriptFrame(); }`
  (INLINE_DEPTH_REVISIT lever 4); a plain T at the loop foot gives 4124 / 4028. Retail `fld last ; fcomp Upper ; test ah,1 ; je upper-block`
  is the high-to-low cascade `if (last >= Upper) {...} else if (last > Stage3FX) ...` (same bytes as `!(last >= Upper)`), not `if (last < Upper)`.
- New tool: $A/t2/fas.sh <src> [func] prints the /FAs frame map (named locals, temporaries collapsed) of one function, esp-relative.

## Coordinator notice (2026-12-08)
Account B's opt-in FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_GUARDTOPOSH (engine/CQ_BowerstoneTownLifeIntroScript.h, main after
618b3525d0): no row of mine includes that header; ppcheck (main checkout v $W) same for b1. Overlay $A/HEADERS empty.

## New header macros
None.

## Not attempted (context budget)
Retries 0x00E8D2D0, 0x00D0FE80, 0x00D767F0 and the large rows 0x00F1CCE0, 0x00CE1C90, 0x00D45DD0. The seven coordinator-held rows untouched.
- 0x00D767F0 hint: T1B9's residue is a slot-ranking swap (string temp v talkingPoint); $A/t2/fas.sh shows c2's ranking per variant in one compile.

## Tools added
- $A/t2/fas.sh <src> [func]: /FAs frame map of one function (esp-relative, temporaries collapsed).
- $A/t2/gname.py <ann.txt>: names indirect calls by CGameScriptInterfaceBase.h slot comments.
