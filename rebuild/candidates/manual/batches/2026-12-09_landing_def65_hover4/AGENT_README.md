# run hover4 (agent DEF65, 2026-12-09): CRadialArea::IsPosInArea and the two hover-state __find_if instances onto shared headers (PRIORITY beh71 rest)

HAND_TABLE_CHANGES is empty. One header (HEADERS/engine/NCreatureMode_CModeHoverBase.h), **byte-identical to run hover3's** (either order; land
hover3's header once). No test change, no self respell, no table line. 3 rows, all ACCEPT non-strict. Independent of mainsa / mainsb.

| row (self unchanged) | before | after |
|---|---|---|
| 0x008EA3F0 `?IsPosInArea@CRadialArea@CModeHoverBase@NCreatureMode@@QBE_NABVC2DVector@@_N@Z` | row-local CRadialArea / C2DVector | shared header (opt-in `FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES`) + engine/C2DVector.h (`FABLE_RETAIL_C2DVECTOR`), `pos.GetMagnitude()` |
| 0x008EBB50 `??$__find_if@...VCIsValidHoverStateForMovementType@23@@std@@...random_access_iterator_tag...` | row-local classes and a hand-written unrolled loop | explicit instantiation of stlport/fable_algorithm.h `__find_if` (`FABLE_RETAIL_STLP_FIND_IF_INPUT`, `_RANDOM_ACCESS`, `_RANDOM_ACCESS_BODY`); the predicate's inline operator() is defined in the row; a same-TU noinline IsPosInArea stand-in is kept (as at HEAD) |
| 0x008EBC90 `??$__find_if@...VCIsValidHoverStateForVelocity@23@@std@@...` | same | same |

## Strict grade of the two __find_if rows: read before landing (RULINGS_NEEDED RN65-1)
- Non-strict: HEAD, new, after tables: 3 RELOCATION_MATCH PASS.
- Strict: HEAD is HEADER_POLICY for all three. New: 0x008EA3F0 RELOCATION_MATCH PASS; 0x008EBB50 / 0x008EBC90 **LEAF_MISMATCH, test PASS**.
  Cause: LANDVERIFY_STRICT_LEAF wants leaf == graded symbol (verify_and_land.py:506-509) and the landed leaf_given of both rows is a
  truncated prefix of the symbol (self_symbols.tsv column 4, payload leaf). The object symbol equals the full self spelling.
- evidence/ALT_FULL_LEAF.txt: on a copy, with only the `// Leaf:` line set to the full symbol, all three grade strict RELOCATION_MATCH PASS.
  The handed-back rows keep the landed (prefix) leaf line, because the full line needs leaf_given respelt in self_symbols.tsv.
  Choices: land as is (non-strict), respell the leaf line + leaf_given (two lines given in ALT_FULL_LEAF.txt), or pull the two rows.

## Gates (evidence/)
- relsym 0 problems (HEAD, new, after). pk_all (worktree; main + run): no NEQ; EQ / NOADDR only. Post simulation 0 holds, leaf-line OK.
- ppcheck 3 same. logs/ppid.txt: 8 landed includers same, control 3 DIFF (rows that define an opt-in). vtgate2 / vtmi OK x3 (HEAD and new).
  purity genuine x3. passchk 0 bad. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- Witness: control reproduced, 0 of 3 rows with a missing pair, no derived line. Tracker (main, worktree): no move.

## Tables
SELF_SYMBOLS / TABLE_CHANGES / relabel / CATALOG_CHANGES / T3_PULL: none. No reloc_bindings line deleted or respelt.
