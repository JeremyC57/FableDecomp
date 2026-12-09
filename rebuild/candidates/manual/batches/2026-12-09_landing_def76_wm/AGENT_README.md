# run wm (agent DEF76, 2026-12-09): 0x01436E8C GPEngineWorldMap: the two remaining stand-in binders

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 1 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 02a2b04326.
Rows (2; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 00b77e20 00b63010.

| row | self (old = new) | change |
|---|---|---|
| 0x00B77E20 | `?RenderSeaNonReflectiveForeground@CEngineWaterRenderer@@AAEXM@Z` | data respell (queue lines 9903 / 12521): the stand-in `g_pEngineEnvironment` (row-local CEngineEnvironmentManagerView) at 0x01436E8C becomes `NEngineInternal::GPEngineWorldMap` (?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A, both PDBs) with its PDB type |
| 0x00B63010 | `?RenderBaseBand@CEngineSkyRenderer@@AAEXXZ` | data respell (queue lines 9903 / 12521): the stand-in `g_pEngineState_01436e8c` (row-local SEngineState_01436e8c) at 0x01436E8C becomes `NEngineInternal::GPEngineWorldMap` (?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A, both PDBs) with its PDB type |

## What
0x01436E8C is `NEngineInternal::GPEngineWorldMap` (both PDBs + Ego_d carved set, evidence/PDB_names.txt; table witness 0x00B484B0, 57 objects in the census). Two rows bound it under row-local stand-ins, each with its own table line: `g_pEngineEnvironment` typed `CEngineEnvironmentManagerView*` (0x00B77E20) and `g_pEngineState_01436e8c` typed `SEngineState_01436e8c*` (0x00B63010). Both now declare `class CEngineWorldMap; namespace NEngineInternal { extern CEngineWorldMap* GPEngineWorldMap; }` and reach their row-local view of the +0x198 chain by `reinterpret_cast` at the one use (bytes unchanged). Both lines are deleted; the address has one spelling.

## Evidence / inference
- evidence/CENSUS_compile.txt (215 landed sources compiled at HEAD: every source naming the global or a stand-in, plus every includer of engine/CEngineMap.h): only these two objects reference a non-PDB spelling at 0x01436E8C.
- The six rows DEF75's HELD list named as "header-default `g_pEngineWorldMap`" binders are not: 0x00B439C0 / 0x00B41770 / 0x00B43720 / 0x00B43870 reference the PDB spelling, 0x00BEAB40 / 0x00BE6880 reference no data symbol at the address. No object references `?g_pEngineWorldMap@@3PAVCEngineWorldMap@@A`; the `#else` branch of engine/CEngineMap.h (line 188) is unreferenced at object level (FLAGS F-DEF76-3; header not edited).
- evidence/COPYCMP_head_new.txt: HEAD object v new object per row.
- Inferred: nothing in the name. That no source outside the 215 binds another spelling rests on the table having no further line at the address.

## Not done / inherited (identical at HEAD)
- Both rows keep their row-local view chains (CEngineEnvironmentManagerView / CEnvironmentOwner ..., SEngineState_01436e8c / CEnvironmentProvider ...) instead of engine/CEngineWorldMap.h `PeekGameWorld()->DrawGetEnvironment()->PeekInterpolatedParams()` (the shape of 0x00BEA110 line 87): DEBT D-DEF76-2. Not attempted here.
- Tests are self-contained: unchanged, not shipped. Strict grade: no verdict line at head or new (identical). WARN lines, relsym problems and pk NEQ copies are HEAD's.

## Table (TABLE_CHANGES, 2 lines: 2 deletes, 0 adds)
- delete `?g_pEngineEnvironment@@3PAUCEngineEnvironmentManagerView@@A` -> 01436e8c (witness 00b77e20)
- delete `?g_pEngineState_01436e8c@@3PAUSEngineState_01436e8c@@A` -> 01436e8c (witness 00b63010)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 9903 | land1115ga | 01436e8c | ?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A | partial -> closed
- 12521 | land1122p26 | 01436e8c | ?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 2, new 2, after 2 of 2 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 2 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 2 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 2 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00b77e20 genuine/genuine 00b63010 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 2 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 3, 'reproduced_leaf': 3, 'table_lines': 3}; missing pairs: 0.
- Tracker (main, fresh before): 01436e8c split_fixable -> agree_pdb.
- Coordinator: queue line 4569 (c722) names the made-up `?g_pEngineWorldMap@@3PAVCEngineWorldMap@@A` as the correct symbol at 0x01436E8C; no object binds it (census) and it reads `open` after this run. Superseded by lines 9903 / 12521 (closed by this run): annotate.
