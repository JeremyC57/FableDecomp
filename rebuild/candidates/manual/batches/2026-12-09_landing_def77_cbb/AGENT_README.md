# run cbb (agent DEF77, 2026-12-09): 0x00B86A10 re-identified as CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer; its two binders onto NEngineInternal::GPDisplayManager and CDisplayManager::CopyBackBufferToTexture (RN76-1)

HAND_TABLE_CHANGES: 0 lines. Headers changed: see below. Tests shipped in tests/. relabel.tsv: 1 line (catalog Module + label). No catalog-flag or descriptive change. SELF_SYMBOLS: 1 lines. 2 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 005cac7000.
Rows (1; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 00b86a10.

| row | self (new; old in brackets) | change |
|---|---|---|
| 0x00B86A10 | `?CaptureBackBuffer@CEngineScreenEffectDisplacementRenderer@@AAEXXZ` (old `?BoughtSomething@CAIStateGroup_BuyFromSeller@@QAEXXZ`) | re-identification (RN76-1): the row is CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer (Ego_r.pdb 0x00A2D560 + FableWin.pdb 0x02DBA910), landed under the propagated label CAIStateGroup_BuyFromSeller::BoughtSomething |

## What
RN76-1, done as one run: the row is re-identified and both binders move with it.
- Identity: retail 0x00B86A10 is `?CaptureBackBuffer@CEngineScreenEffectDisplacementRenderer@@AAEXXZ` (Ego_r.pdb 0x00A2D560 + FableWin.pdb 0x02DBA910, two PDB sets;
  evidence/IDENTITY.txt). It was landed as `CAIStateGroup_BuyFromSeller::BoughtSomething` (a propagated label, in no PDB set at this shape) over a pad model with
  the made-up binders `g_buyHost_b86a10` (0x01436E1C) and `FableBuyHelper_b86a10` (0x009BF5E0).
- New row: the class's own private member on engine/CEngineScreenEffectDisplacementRenderer.h (retail `_MEMBERS` branch),
  `BackBufferCopyTexture = &NEngineInternal::GPDisplayManager->CopyBackBufferToTexture();` with engine/CDisplayManager.h (`_BACKSCREEN`). The object has
  exactly three symbols, all PDB spellings (evidence/CENSUS_compile.txt). Bytes and both relocations unchanged (evidence/COPYCMP_head_new.txt).
- Header (HEADERS/engine/CEngineScreenEffectDisplacementRenderer.h, add-only): new opt-in `FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_CAPTUREBACKBUFFER`
  declaring the private `void CaptureBackBuffer();` (declaration only, no layout change). evidence/PPID_includers.txt: 26 includers preprocess the same, the row is
  the positive control. Main's copy of the header equals the worktree's (cmp).
- Test (tests/00b86a10_test.cpp): re-ported self-contained model under the real names. The pass pattern stays the catalog's `BOUGHT_OK` (a misnomer now; the run
  form has no catalog PassPattern column: flagged, F-DEF77-1).
- relabel.tsv: 1 line (Module CEngineScreenEffectDisplacementRenderer, name CaptureBackBuffer; the form of the landed def71_ctex batch: the file keeps its name).
  SELF_SYMBOLS.tsv: 1 line. The STANDIN_LEAF warning in GRADE_new / GRADE_after is the catalog label of HEAD (vland reads build_candidates.ps1); with the payload
  relabelled the strict grade is RELOCATION_MATCH PASS `CEngineScreenEffectDisplacementRenderer::?CaptureBackBuffer...` (evidence/GRADE_relabelled_st.txt; the
  warning text there still quotes the unchanged catalog file).

## Evidence / inference
- Verified: both PDB publics at the matched function addresses; the caller-order pairing (seven callers of CopyBackBufferToTexture in retail and in ego_r.exe);
  the Ego_r layout (+0xC BackBufferCopyTexture); no retail reference to 0x00B86A10 and no reloc_bindings line targeting it (so no binder of the old self exists);
  the two stand-in identifiers occur in this row and its test only (evidence/CENSUS_only_binder.txt, worktree and main).
- T3: no line names this row. nf311 0x009BF5E0 / nf321 0x00B88ED0 are about another binder (0x00B88ED0 returns CTexture* for the PDB CTexture&); this row binds
  the PDB spelling and is not listed (evidence/ROWCHK.txt); land_check pre passes.
- Inferred: that the coordinator's relabel step updates the catalog Module / the auto-re-candidates label as it did for def71_ctex (not run here).

## Not done
- The file name (CAIStateGroupBuyFromSeller_BoughtSomething_00b86a10.cpp) and the pass pattern keep the old label.
- Other rows still carry the propagated BoughtSomething label (self_symbols: 0047cfee, 006bf7b0, 007e5950, 007f2100): not examined (FLAGS F-DEF77-2).

## Table (TABLE_CHANGES, 2 lines: 2 deletes, 0 adds)
- delete `?g_buyHost_b86a10@@3PAUCBuyHost@@A` -> 01436e1c (witness 00b86a10)
- delete `?FableBuyHelper_b86a10@@YIPAXPAUCBuyHost@@@Z` -> 009bf5e0 (witness 00b86a10)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 8889 | land1011cr | 01436e1c | ?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 1, new 1, after 1 of 1 rows. Strict: head 0, new 1; verdict lines differ by design: HEAD strict rejects the pad model (no verdict line, WARN SHARED_HEADER_AVAILABLE), the new row passes strict.
- relsym: head `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00b86a10 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 2 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 0}; missing pairs: 0.
- Tracker (main, fresh before): 00b86a10 standin -> agree_pdb; 01436e1c split_fixable -> agree_pdb.
