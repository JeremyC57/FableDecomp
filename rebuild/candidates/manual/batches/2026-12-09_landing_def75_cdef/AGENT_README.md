# run cdef (agent DEF75, 2026-12-09): 0x005D94B0 CacheDef: nine of the eleven public-static binders onto the PDB private static (two held behind T3 nf303)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 0 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at d25509e7fb.
Rows (9; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 005d9630 005d96a0 005d9730 005d9830 005d9870 005d98f0 005d9930 005d9970 005d9c60.

| row | self (old = new) | change |
|---|---|---|
| 0x005D9630 | `?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D96A0 | `?GetEngineGraphic@CTCInventoryItem@@SI?AVCEngineGraphic@@J@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D9730 | `?GetStartingRightHandedSet@CTCInventoryItem@@SI?AVCRightHandedSet@@J@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D9830 | `?IsExpression@CTCInventoryItem@@SI_NJ@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D9870 | `?IsAugmentation@CTCInventoryItem@@SI_NJ@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D98F0 | `?IsHeroTitle@CTCInventoryItem@@SI_NJ@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D9930 | `?IsTrophy@CTCInventoryItem@@SI_NJ@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D9970 | `?IsBook@CTCInventoryItem@@SI_NJ@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |
| 0x005D9C60 | `?IsClothing@CTCInventoryItem@@SI_NJ@Z` | access fix (toward queue lines 10524 10634 10783 on 0x005D94B0 |

## What
0x005D94B0 `CTCInventoryItem::CacheDef` is `?CacheDef@CTCInventoryItem@@CI_NJ@Z` (private static __fastcall; Ego_r.pdb + FableWin.pdb; the self row and 13 binders already spell it). The tracker showed one wrong binder (0x005D97F0, the table witness of the public-static `...@@SI_NJ@Z`); the compile census (evidence/CENSUS_compile.txt: all 28 landed sources naming CacheDef, compiled at HEAD) finds **eleven** objects referencing the SI spelling. Nine of them are this run: each row-local CTCInventoryItem now declares CacheDef under `private:` (one access line; the callers are members). evidence/CENSUS_new_objects.txt: all nine new objects reference the CI spelling only; evidence/COPYCMP_head_new.txt: bytes equal, same relocation offsets and types, only that substitution.

## Held: 0x005D97F0 and 0x005D98B0 (the other two wrong binders)
A first pass with all eleven rows was stopped by land_check pre (evidence/land_check_pre_11rows_STOPPED.txt): both rows carry a T3 nf303 census line as TARGETS (free-function stand-in table lines `?IsAugmentation@@YI_NJ@Z` -> 005d97f0 from 0x005CBCEA and `?IsTutorialSubDefItem@@YI_NJ@Z` -> 005d98b0 from 0x005BE028). Those lines are about their callers, not about CacheDef, but they hold the rows. So: **no table change** (the SI line keeps its witness 0x005D97F0, which still binds it), no tracker move, queue lines 10524 / 10634 / 10783 stay partial. When the two nf303 lines are closed, the same one-line access fix in 0x005D97F0 and 0x005D98B0 plus the delete of `?CacheDef@CTCInventoryItem@@SI_NJ@Z 005d94b0 005d97f0` closes the three queue lines (the edited sources for both rows gate RELOCATION_MATCH PASS; kept in the agent dir x/keep/cdef/).

## Not done / inherited (identical at HEAD)
- The rows keep their row-local CTCInventoryItem / CDefPointer models and the made-up statics `s_CachedThingDef` / `s_CachedItemDef` (three table spellings at 0x013B8C14 besides the PDB `MostRecentThingDef`): strict 0, relsym problems and the GetSubDef<T> NEQ stand-in copies are HEAD's. A real port onto engine/CTCInventoryItem.h (FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF, as 0x005D96F0) is the proper fix and is open (DEBT).

## Table (TABLE_CHANGES, 0 lines: 0 deletes, 0 adds)
- No table change (see Held). Census: evidence/CENSUS_compile.txt (compile census at HEAD) and evidence/CENSUS_new_objects.txt.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 9, new 9, after 9 of 9 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 9 objects, 6 problems, 0 vftables unbound at the retail address`; new `relsym: 9 objects, 6 problems, 0 vftables unbound at the retail address`; after `relsym: 9 objects, 6 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 5 distinct NEQ: 0042b248 `??$GetSubDef@VCAugmentationDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCAugmentationDef@@@@@Z`, 005b1e5a `??$GetSubDef@VCHeroTitleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroTitleDef@@@@@Z`, 005da240 `??$GetSubDef@VCExpressionSubDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCExpressionSubDef@@@@@Z`, 005da300 `??$GetSubDef@VCTrophyDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTrophyDef@@@@@Z`, 005da3c0 `??$GetSubDef@VCCarriedReadableDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCarriedReadableDef@@@@@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 005d9630 genuine/genuine 005d96a0 genuine/genuine 005d9730 genuine/genuine 005d9830 genuine/genuine 005d9870 genuine/genuine 005d98f0 genuine/genuine 005d9930 genuine/genuine 005d9970 genuine/genuine 005d9c60 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 9 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 6, 'reproduced': 6, 'reproduced_leaf': 6}; missing pairs: 0.
- Tracker (main, fresh before): .
