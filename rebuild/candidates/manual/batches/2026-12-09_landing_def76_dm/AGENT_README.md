# run dm (agent DEF76, 2026-12-09): 0x01436E1C GPDisplayManager: the four remaining binders of three made-up spellings (0x00B86A10's stand-in stays: RN76-1)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 0 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 02a2b04326.
Rows (4; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 00bea110 00b2cb40 00b5a160 00b99d90.

| row | self (old = new) | change |
|---|---|---|
| 0x00BEA110 | `?UpdateConstants@CEngineWaterSettings@@QAEXABVCEngineComponentRenderParams@@@Z` | data respell (queue line 8889): the made-up `g_pDisplayManager_01436e1c` at 0x01436E1C becomes `NEngineInternal::GPDisplayManager` (?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A, both PDBs + Ego_d set) |
| 0x00B2CB40 | `??0CEngineSurfaceCompositionManager@@QAE@XZ` | data respell (queue line 8889): the made-up `g_pDisplayManager_01436e1c` at 0x01436E1C becomes `NEngineInternal::GPDisplayManager` (?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A, both PDBs + Ego_d set) |
| 0x00B5A160 | `?UpdateUVs@CEngineScreenEffectColourFilter_UpdateUVs@@QAEXXZ` | data respell (queue line 8889): the stand-in `g_pDisplayManager_01436e1c`, typed with the row-local view CDisplayManager_01436e1c, becomes `NEngineInternal::GPDisplayManager` with its PDB type |
| 0x00B99D90 | `??0CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE@PAUCEngineSceneArray@@@Z` | data respell (queue line 8889): the stand-in `g_pEngineDisplay` (row-local empty CEngineDisplay) becomes `NEngineInternal::GPDisplayManager` |

## What
0x01436E1C is `NEngineInternal::GPDisplayManager` (both PDBs + Ego_d carved set, evidence/PDB_names.txt; bound by 0x00B24690 and 42 other objects). Three made-up spellings had a table line each: class-typed `g_pDisplayManager_01436e1c` (witness 0x00B2CB40; also 0x00BEA110), the same identifier typed with the row-local view struct `CDisplayManager_01436e1c` (0x00B5A160) and `g_pEngineDisplay` typed with a row-local empty `CEngineDisplay` (0x00B99D90). All four binders now bind the PDB symbol and the three lines are deleted.
- 0x00BEA110 / 0x00B2CB40: identifier only. Both include engine/CDisplayManager.h, which declares a global-scope `GPDisplayManager` (another global, 0x013B8390): the rows declare `namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }` and qualify every use.
- 0x00B99D90: the row already declared `class CDisplayManager { GetPixelShaderVersion }` and cast the stand-in to it; the global is now declared with that class, the cast and the empty CEngineDisplay struct are gone.
- 0x00B5A160: the global has its PDB type (forward-declared `class CDisplayManager`); the row-local view `CDisplayManager_01436e1c` stays and is reached by `reinterpret_cast` at the one use (a pointer reinterpretation: bytes unchanged).

## Evidence / inference
- evidence/CENSUS_compile.txt (215 landed sources compiled at HEAD, object symbols): the old spellings are referenced by exactly these four rows plus 0x00B86A10's own `?g_buyHost_b86a10@@3PAUCBuyHost@@A`. evidence/CENSUS_only_binder.txt is the identifier grep (worktree and main); its other hits are comments, a dead extern (0x00B5AF80) or a member type (`CEngineDisplay* PDisplay` in 0x00AB5D00), none a binder at object level.
- New objects: llvm-nm of each lvw_new_ns object shows `?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A` and no old spelling (mktab3 asserts it).
- evidence/COPYCMP_head_new.txt: HEAD object v new object per row.
- Inferred: that no source outside the census list binds an old spelling under an identifier the grep did not look for; the table has no further line at 0x01436E1C, and an untabled symbol cannot grade RELOCATION_MATCH.

## Coordinator
- 0x01436E1C does NOT reach agree_pdb and queue line 8889 stays partial: `?g_buyHost_b86a10@@3PAUCBuyHost@@A` (witness 0x00B86A10) remains. That row is a mis-identified stand-in (F-DEF74-6; RULINGS_NEEDED RN76-1): not respelled here.
- 0x00B5AF80 (DEF75's list) is not a binder: its `extern CDisplayManager* g_pDisplayManager_01436e1c;` is dead (object references no data symbol at the address). Left untouched; FLAGS F-DEF76-2.
- 0x00BEA110 is mentioned in B's batches/2026-11-19_landing_hand3c_b28_b31/payload.json inside the text of row 0x00B53F60; it is not a row of that batch (evidence/ROWCHK.txt).

## Not done / inherited (identical at HEAD)
- 0x00B5A160 keeps its row-local view and C2DCoordI / CTVertexColTex1 models (DEBT D-DEF76-1): the port onto engine/CDisplayManager.h (`PeekBackBufferResolution`, the form of 0x00BEA110) compiles and was tried once, but the header fails the run's clang gate in this row (D3D types unknown to clang; rows that already include it carry the same errors at HEAD). The tried source is x/keep/00b5a160_header_form.cpp in the agent dir (not graded).
- Tests are self-contained models with their own globals: unchanged, not shipped.
- All WARN lines (SHARED_HEADER_AVAILABLE, RELOC_NAME on 0x00B2CB40), strict verdicts, relsym problems and pk NEQ copies are HEAD's.

## Table (TABLE_CHANGES, 3 lines: 3 deletes, 0 adds)
- delete `?g_pDisplayManager_01436e1c@@3PAUCDisplayManager_01436e1c@@A` -> 01436e1c (witness 00b5a160)
- delete `?g_pDisplayManager_01436e1c@@3PAVCDisplayManager@@A` -> 01436e1c (witness 00b2cb40)
- delete `?g_pEngineDisplay@@3PAUCEngineDisplay@@A` -> 01436e1c (witness 00b99d90)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 4, new 4, after 4 of 4 rows. Strict: head 2, new 2; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 4 objects, 2 problems, 0 vftables unbound at the retail address`; new `relsym: 4 objects, 2 problems, 0 vftables unbound at the retail address`; after `relsym: 4 objects, 2 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00bea110 retail_asm/retail_asm 00b2cb40 genuine/genuine 00b5a160 genuine/genuine 00b99d90 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 4 same / 0 DIFF; vtgate2 / vtmi: see VTGATE2.txt.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 7, 'reproduced_leaf': 6, 'table_lines': 7, 'reproduced_slot': 1}; missing pairs: 0.
- Tracker (main, fresh before): .
- vtgate2 / vtmi BAD on 0x00B2CB40 and 0x00B99D90 at HEAD and at new alike (inherited; evidence/VTGATE2.txt). Tracker: no move (0x01436E1C keeps the 0x00B86A10 stand-in line); no queue line changes.
