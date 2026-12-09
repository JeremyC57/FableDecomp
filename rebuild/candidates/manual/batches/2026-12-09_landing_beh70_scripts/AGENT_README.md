# BEH70 run scripts (land_scripted, PRIORITY beh69 headers): the two script headers, their includer moves, the 0x00EED030 file rename

16 rows, every one same bytes (a pure includer move): 9 CGlobal_ToggleTimeDisplayScript rows onto the NEW engine/CGlobal_ToggleTimeDisplayScript.h,
7 CExpression_PickpocketScript rows onto an add-only opt-in of engine/CExpression_PickpocketScript.h. No self changes, no table changes, no tracker moves.

| rows | change |
|---|---|
| 0x00EECEF0 ctor, 0x00EECF10 Init, 0x00EECF20 Main, 0x00EECF70 RegisterMain, 0x00EED000 / 0x00EED010 CSpawnedFunc<..> SuspendableProcess / ??_G, 0x00EED030 OnPersist, 0x00EED060 Alloc | row-local `NScript::CGlobal_ToggleTimeDisplayScript` (on CScriptBase with its own Game, or on CLevelScriptNoMasterBase, or an empty `{ }`) -> `#include "engine/CGlobal_ToggleTimeDisplayScript.h"`; the rows' duplicate sizeof asserts go (the header has it) |
| 0x00EED090 ??_G | unchanged thin row (includes 0x00EECEF0's TU); regraded against the ported owner |
| 0x00EEAEC0 ctor, 0x00EEAEE0 Init, 0x00EEB670 RegisterMain, 0x00EEB700 / 0x00EEB710 CSpawnedFunc<..>, 0x00EEB730 Alloc | row-local `NScript::CExpression_PickpocketScript` -> `#define FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE` + `#include "engine/CExpression_PickpocketScript.h"` |
| 0x00EEB760 ??_G | unchanged thin row (includes 0x00EEAEC0's TU); regraded against the ported owner |

Not touched: 0x00EEAEF0 CExpression_PickpocketScript::Main is B's landed row (batches/2026-12-08_landing_acctB_b12a14); it stays on the header's
default path (CScriptBase + its own Game, B's model), graded as an includer below. FLAGS.tsv records it for B / the coordinator.

## Headers (HEADERS/)
- **engine/CGlobal_ToggleTimeDisplayScript.h, NEW** (0 includers at HEAD): the landing_beh68_uTD request, in the CGlobal_DebugCycleThroughSpeechScript.h /
  CExpression_FishScript.h form. `#error` unless FABLE_RETAIL_NSCRIPT; class on CLevelScriptNoMasterBase with the constructor in the class (out-of-line
  copy 0x00EECEF0 pick-any), RegisterMain / Main / Init / OnPersist, static Alloc, `bool TimeDisplayActive` +0x44; plain FABLE_STATIC_ASSERT sizeof 0x48
  (new assert, rebuild_abi.h rule). A row that inlines the constructor defines FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE itself (the Alloc does).
- **engine/CExpression_PickpocketScript.h, add-only** (B12A run 14's header; brief header set): new opt-in `FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE`
  (the FABLE_RETAIL_CEXPRESSION_FISHSCRIPT_NOMASTERBASE form): the class on CLevelScriptNoMasterBase, constructor in the class, Alloc / RegisterMain / Main / Init.
  The `#else` branch is the HEAD class text unchanged. The one plain `FABLE_STATIC_ASSERT` (line 28 at HEAD) moved below the block, so it is pinned
  `FABLE_STATIC_ASSERT_AT(28, ...)` (same typedef name `fable_static_assert_28`, the pin_asserts.py rule).
- Evidence (evidence/PDB_BASES.txt): both classes' first LF_BCLASS is `CLevelScriptNoMasterBase` in Ego_r.pdb and FableWin.pdb (llvm-pdbutil on the
  4 KB repacks); Ego_r TimeDisplayActive +88 = retail +0x44.
- hdrcheck2 (evidence/hdrcheck2.txt): Pickpocket `FABLE_RETAIL_NSCRIPT=same[148]` (the default path every includer takes); the bare default and the
  new macro alone stop at the header's own `#error` (cpp-err), as for every NScript header. Toggle header NEW.
- ppid (evidence/PPID_includers.txt): the one landed includer of either header, 0x00EEAEF0, preprocesses identically; controls: the 14 ported rows DIFF,
  the 2 thin rows same (ppid's tree keeps the worktree's src/, so they see the HEAD owners). The new macro has 0 hits at HEAD.

## Gates
- vland --recheck-landed (logs/vland_*.log), new: all 16 PASS strict and non-strict (12 RELOCATION_MATCH, 4 MATCH), 0 WARN. HEAD strict: the 6
  Pickpocket rows were HEADER_POLICY (SHARED_HEADER_AVAILABLE engine/CExpression_PickpocketScript.h) -> now PASS.
- **No byte change** (evidence/OBJEQ_head_v_new.txt): 12 objects EQUAL raw; the 4 scaffolding-holding objects (0x00EECEF0 / 0x00EED090 / 0x00EEAEC0 /
  0x00EEB760) EQUAL once the per-TU anonymous-namespace hash of the scaffolding helper's name is normalised (GOTCHAS nf86; the only raw difference).
- Thin rows (evidence/THIN_ROWS_owner_resolution.txt): the new-side compile of 0x00EED090 / 0x00EEB760 reads the PORTED owner (an overlay dir holding
  src/compiled/<owner Source> = rows/<owner>.cpp), not the worktree's, so their EQUAL is not vacuous.
- Includer 0x00EEAEF0 (B's row, not edited; evidence/INCLUDER_00eeaef0.txt): RELOCATION_MATCH PASS strict and non-strict, HEAD and new.
- pk (logs/pk.txt, evidence/pk_new_*.tsv): per row the same EQ / NEQ / NOADDR counts as HEAD, 0 new NEQ; GAINED / LOST only the scaffolding helper's
  anonymous-namespace name (4 rows). vtgate2: BAD, identical to HEAD (evidence/vtgate2_head.txt: the no-retail-vftable ??_7 lines).
- trksim2: no moves (EXPECTED_MOVES.tsv header only). 9 rows have no self_symbols line at HEAD; SELF_SYMBOLS.tsv carries them (the lander's step 4b).
- land_check pre (no claim): PASS. witsim: 0 rows with a missing pair, 0 add lines, 0 slot adds. Control: 4 of 8 table lines witnessed by 0x00EED060
  (its vftable slots Init / Main / OnPersist / RegisterMain) NOT_REPRODUCED by the compile-only control; table and object are both unchanged by
  this run (0x00EED060 EQUAL HEAD), so the same at HEAD.

## Catalog (CATALOG_CHANGES.tsv)
- The 0x00EED030 file rename: Source `00/ee/unattributed_PersistTransferTimeDisplayActive00eed030_00eed030.cpp` ->
  `00/ee/NScriptCGlobalToggleTimeDisplayScript_OnPersist_00eed030.cpp` and its TestSource likewise (the siblings' form). Nothing #includes the old
  path. land_scripted writes rows/00eed030.cpp to the catalog Source: rename (git mv) the file and test, then the catalog line, then land.

## Not in this run
- The scaffolding of 0x00EECEF0 / 0x00EEAEC0 stays here (pure move); run `scaff` replaces it with thin rows and must land after this run.
- R-NFB11-3 not needed: strict passes.
