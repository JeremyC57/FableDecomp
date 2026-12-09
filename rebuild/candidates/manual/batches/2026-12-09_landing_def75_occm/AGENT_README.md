# run occm (agent DEF75, 2026-12-09): 0x01436E58 GPPrimitiveOcclusionManager: the five binders of the made-up g_pPrimitiveOcclusionManager (two mangled spellings)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 1 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at d25509e7fb.
Rows (5; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 00babf70 00b9a4a0 00b91140 00b92450 00b936e0.

| row | self (old = new) | change |
|---|---|---|
| 0x00BABF70 | `?RenderPrimitive@CEnginePrimitiveManagerRepeatedZSprites@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@JAAVCEngineSubPrimitiveChain@@@Z` | data respell (queue lines 2375 / 7126): the made-up `g_pPrimitiveOcclusionManager` at 0x01436E58 becomes `NEngineInternal::GPPrimitiveOcclusionManager` (?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A |
| 0x00B9A4A0 | `?RenderPrimitive@CEnginePrimitiveManagerRepeatedStaticMeshes@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z` | data respell (queue lines 2375 / 7126): the made-up `g_pPrimitiveOcclusionManager` at 0x01436E58 becomes `NEngineInternal::GPPrimitiveOcclusionManager` (?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A |
| 0x00B91140 | `?RenderBoundingBox@CEnginePrimitiveManagerOcclusionBase@@QAEXPAVCEngineInternalPrimitiveOcclusionBase@@@Z` | data respell (queue lines 2375 / 7126): the made-up `g_pPrimitiveOcclusionManager` at 0x01436E58 becomes `NEngineInternal::GPPrimitiveOcclusionManager` (?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A |
| 0x00B92450 | `?DeleteOcclusionGroup@CEngineSceneGridCell@@QAEXJ_N@Z` | data respell (queue lines 2375 / 7126): the made-up `g_pPrimitiveOcclusionManager`, declared with the row's own derived view type CEnginePrimitiveOcclusionManagerMethods (a second mangled spelling), becomes `NEngineInternal::GPPrimitiveOcclusionManager` (?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A |
| 0x00B936E0 | `?CheckVisibilityResults@CEngineSceneGridCell@@AAE_NW4EEngineOcclusionLayer@@KK_N@Z` | data respell (queue lines 2375 / 7126): the made-up `g_pPrimitiveOcclusionManager`, declared with the row's own derived view type CEnginePrimitiveOcclusionManagerMethods (a second mangled spelling), becomes `NEngineInternal::GPPrimitiveOcclusionManager` (?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A |

## What
0x01436E58 is `NEngineInternal::GPPrimitiveOcclusionManager` (both PDBs + Ego_d carved set; bound by 0x00B92300 and seven other rows). The made-up `g_pPrimitiveOcclusionManager` had two mangled spellings and two table lines: class-typed (witness 0x00B91140; also 0x00BABF70, 0x00B9A4A0) and typed with a row-local derived view struct `CEnginePrimitiveOcclusionManagerMethods` (witness 0x00B92450; also 0x00B936E0). All five binders are respelled; in the two view rows the global is declared with the PDB type and the view's member declarations are reached by `static_cast<CEnginePrimitiveOcclusionManagerMethods*>(...)` at the use (a derived-to-base no-op: bytes unchanged). Both table lines are deleted; the address has one spelling.

## Evidence / inference
- Compile census (evidence/CENSUS_compile.txt: all 31 landed sources naming PrimitiveOcclusionManager, compiled at HEAD): the two old spellings are referenced by exactly the five run rows; eight other objects reference the PDB spelling; no object references a global-scope `?GPPrimitiveOcclusionManager@@3...` (the rows 0x00BA1140 / 0x00BD71B0 that seem to declare one do so inside a namespace block). Identifier grep census: evidence/CENSUS_only_binder.txt.
- evidence/COPYCMP_head_new.txt: in every row the only differing section is the leaf (and for 0x00B9A4A0 the sections listed there), bytes equal, same relocation offsets and types, only the symbol substitution.
- Inferred: nothing in the name.

## Coordinator
- Queue line 2375 (c639) names the made-up class-typed `?g_pPrimitiveOcclusionManager@@3PAVCEnginePrimitiveOcclusionManager@@A` as the correct symbol; it is superseded by line 7126 (the PDB spelling, partial -> closed) and reads `open` after this run (nobody binds it): annotate it.
- Same-TU copies that carry the substitution: `?IsOccluded@CEngineInternalPrimitiveOcclusionBase@@QAE_NW4EEngineOcclusionLayer@@@Z` in 0x00B9A4A0 (an EQ copy) and the static helper section `.text#0` of 0x00B92450; none of the run's NEQ copies changes.

## Not done / inherited (identical at HEAD)
- Rows 0x00BABF70 / 0x00B9A4A0 still bind the old GPSubPrimitiveRenderer spelling (0x01436E74: not mine, T3 nf300). After this run lands they cannot be reworked from wt_T1B2.
- The view struct stays (DEBT D-DEF75-4). Tests are self-contained copies with their own `g_pPrimitiveOcclusionManager`: unchanged, not shipped.
- relsym 1 problem, the pk NEQ copies (00bac720, 00b9c2e0, 00464ace), purity retail_asm on 0x00B9A4A0, strict 1/1: all HEAD's.

## Table (TABLE_CHANGES, 2 lines: 2 deletes, 0 adds)
- delete `?g_pPrimitiveOcclusionManager@@3PAUCEnginePrimitiveOcclusionManagerMethods@@A` -> 01436e58 (witness 00b92450)
- delete `?g_pPrimitiveOcclusionManager@@3PAVCEnginePrimitiveOcclusionManager@@A` -> 01436e58 (witness 00b91140)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD: the five run rows are the only objects referencing either old spelling) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 2375 | c639 | 01436e58 | ?g_pPrimitiveOcclusionManager@@3PAVCEnginePrimitiveOcclusionManager@@A | partial -> open
- 7126 | land1011v | 01436e58 | ?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 5, new 5, after 5 of 5 rows. Strict: head 1, new 1; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 5 objects, 1 problems, 0 vftables unbound at the retail address`; new `relsym: 5 objects, 1 problems, 0 vftables unbound at the retail address`; after `relsym: 5 objects, 1 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 3 distinct NEQ: 00464ace `??$_M_insert_overflow@USScalarTag@@@CHandleVector@@QAEXPAKABKABUSScalarTag@@K_N@Z`, 00b9c2e0 `?ClipBoundingBox@CShadowClipVolume@@QBE_NABVC3DBoundingBox@@@Z`, 00bac720 `?_M_insert_overflow@?$CVector@PAVCEngineInternalPrimitiveBase@@@@QAEXPAPAVCEngineInternalPrimitiveBase@@ABQAV2@ABU__true_type@@I_N@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00babf70 genuine/genuine 00b9a4a0 retail_asm/retail_asm 00b91140 genuine/genuine 00b92450 genuine/genuine 00b936e0 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 5 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 18, 'reproduced_leaf': 18, 'table_lines': 18}; missing pairs: 0.
- Tracker (main, fresh before): 01436e58 split_fixable -> agree_pdb.
