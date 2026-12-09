# run envdef (agent DEF75, 2026-12-09): 0x01436E24 GPEnvironmentDef: the seven A binders (RN74-2 (a), witness move), with GPDisplayManager / GPEngineWorldMap folded in for three of the rows

HAND_TABLE_CHANGES: 1 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 0 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at d25509e7fb.
Rows (7; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 00b54890 00b54e30 00b625e0 00b72180 00b751f0 00b77370 00be9920.

| row | self (old = new) | change |
|---|---|---|
| 0x00B54890 | `?RenderRain@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z` | data respell (queue land1115gb line 10122, RN74-2 (a)): the made-up `g_pEngineEnvironmentDef` at 0x01436E24 becomes `NEngineInternal::GPEnvironmentDef` (?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B |
| 0x00B54E30 | `?RenderSnow@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z` | data respell (queue land1115gb line 10122, RN74-2 (a)): the made-up `g_pEngineEnvironmentDef` at 0x01436E24 becomes `NEngineInternal::GPEnvironmentDef` (?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B |
| 0x00B625E0 | `??0CEngineSkyRenderer@@QAE@ABVCEngineInit@@@Z` | data respell (queue land1115gb line 10122, RN74-2 (a)): the made-up `g_pEngineEnvironmentDef` at 0x01436E24 becomes `NEngineInternal::GPEnvironmentDef` (?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B |
| 0x00B72180 | `?CreateDynamicTextures@CEngineWaterRenderer@@AAE_N_N00@Z` | data respell (queue land1115gb line 10122, RN74-2 (a)): the made-up `g_pEngineEnvironmentDef` at 0x01436E24 becomes `NEngineInternal::GPEnvironmentDef` (?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B |
| 0x00B751F0 | `?RenderIceForeground@CEngineWaterRenderer@@AAEXM@Z` | data respell (queue land1115gb line 10122, RN74-2 (a)): the made-up `g_pEngineEnvironmentDef` at 0x01436E24 becomes `NEngineInternal::GPEnvironmentDef` (?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B |
| 0x00B77370 | `?RenderSeaReflectiveForeground@CEngineWaterRenderer@@AAEXM@Z` | data respell (queue land1115gb line 10122, RN74-2 (a)): the made-up `g_pEngineEnvironmentDef` at 0x01436E24 becomes `NEngineInternal::GPEnvironmentDef` (?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B |
| 0x00BE9920 | `??0CEngineWaterSettings@@QAE@XZ` | data respell (queue land1115gb line 10122, RN74-2 (a)): the made-up `g_pEngineEnvironmentDef` at 0x01436E24 becomes `NEngineInternal::GPEnvironmentDef` (?GPEnvironmentDef@NEngineInternal@@3PBVCEnvironmentDef@@B |

## What
RN74-2 (a): the seven account-A binders of the made-up `g_pEngineEnvironmentDef` (0x01436E24) now bind the PDB `NEngineInternal::GPEnvironmentDef`. B's landed row 0x00B53F60 (batch 2026-11-19_landing_hand3c_b28_b31) is the one remaining code user (census; main re-read at hand-back: 3 occurrences, unchanged) and is not edited: the old table line stays with its witness moved from 0x00B54890 to 0x00B53F60 (TABLE_CHANGES delete + HAND_TABLE_CHANGES add). Queue line 10122 stays `partial` until B respells that row; no tracker move.

Two more NEngineInternal globals are folded in, only in rows of this run, because a row landed from this worktree cannot be reworked from it again:
- 0x00B54E30: `g_pDisplayManager_01436e1c` (class-typed, 0x01436E1C) -> `NEngineInternal::GPDisplayManager`. No table change (the old spelling's witness is 0x00B2CB40; four other rows still use it: census).
- 0x00B54890 / 0x00B54E30: `g_pEngineWorldMap` (0x01436E8C; a made-up spelling that never had a table line: HEAD's two relsym UNDEF problems) -> `NEngineInternal::GPEngineWorldMap`, in the rows and in the engine/CEngineMap.h inline bodies through the existing opt-in FABLE_RETAIL_CENGINEMAP_GPENGINEWORLDMAP (no header change). relsym problems 3 -> 1.

## Pick-any copies whose relocation symbols change (brief: say so)
0x00B54890 and 0x00B54E30 each emit two same-TU copies that are NEQ at HEAD and stay NEQ: `?PeekLandscapeHeight@CEngineMap@@QBEMJJ@Z` (0x00B439C0, reach-only debt) and `?ClipBoxToLandscape@CEngineWeatherRenderer@@ABE...` (0x00B52DD0, leaf-referenced). The world-map opt-in changes one relocation symbol inside both. evidence/COPYCMP_head_new.txt (tools/copycmp.py, HEAD object v new object, every non-debug section): in all seven rows every differing section has equal bytes, the same relocation offsets and types, and only the symbol substitutions old -> PDB spelling named above; nothing else differs. So a pk gate reading "not identical in HEAD and new" for those two copies is this respell, not a code change. 0x00B751F0 / 0x00B77370 likewise carry the GPEnvironmentDef substitution inside their same-TU copies Set{Ice,SeaReflective}ForegroundTexturesAndUVModes (EQ copies).

## Strict is NOT exactly as at HEAD
Seven new `WARN RELOC_NAME: ?GPEnvironmentDef@NEngineInternal@@... -> 01436e24 labelled 'g_pEngineEnvironmentDef'` (one per row; verdicts otherwise identical, 7 RELOCATION_MATCH PASS strict and non-strict). Cause: reloc_identity.labels() takes the first label per address over sorted ghidra_out/labels_*.tsv, and labels_chunks718_725_2026-11-03.tsv line 287 still says `g_pEngineEnvironmentDef` (the same class of warning HEAD already shows for GPShadowRenderer 0x01436E60 in 0x00B751F0). LABEL_FIXES.tsv proposes the label change for the coordinator; I did not touch ghidra_out.

## Evidence / inference
- Names: evidence/PDB_names.txt (all three: S_PUB32 in Ego_r.pdb and FableWin.pdb, in the Ego_d carved set). GPEngineWorldMap: the header opt-in's own citation plus table line `?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A 01436e8c 00b484b0`.
- Inferred: nothing in the names. That 0x00B53F60 is the only outside user is a grep census (code positions, worktree and main), not a compile census.
- evidence/MAINCHK.txt: all seven rows' HEAD sources and tests are byte-equal in main at hand-back.

## Not done / inherited
- 0x00B625E0: vtgate2 / vtmi BAD and relsym `??_GCShaderBase@@UAEPAXI@Z` (HEAD's, unchanged). Purity retail_asm for 0x00B54890 / 0x00B54E30 (HEAD's). The NEQ copies listed in PK_AFTER_MAIN.txt are all HEAD's.
- 0x01436E1C and 0x01436E8C stay split (other binders: later runs, which must leave 0x00B54890 / 0x00B54E30 alone).

## Table (TABLE_CHANGES, 1 lines: 1 deletes, 0 adds)
- delete `?g_pEngineEnvironmentDef@@3PBVCEnvironmentDef@@B` -> 01436e24 (witness 00b54890)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 7, new 7, after 7 of 7 rows. Strict: head 7, new 7; verdict lines DIFFERENT at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 7 objects, 3 problems, 0 vftables unbound at the retail address`; new `relsym: 7 objects, 1 problems, 0 vftables unbound at the retail address`; after `relsym: 7 objects, 1 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 5 distinct NEQ: 0066e370 `?_M_insert_overflow@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@ABV3@ABU__false_type@2@I_N@Z`, 00b439c0 `?PeekLandscapeHeight@CEngineMap@@QBEMJJ@Z`, 00b52dd0 `?ClipBoxToLandscape@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@@Z`, 00b7c120 `?erase@?$vector@UCPreTransposedBoneMatrix@@V?$allocator@UCPreTransposedBoneMatrix@@@std@@@std@@QAEPAUCPreTransposedBoneMatrix@@PAU3@0@Z`, 00b7edf0 `?resize@?$vector@UCPreTransposedBoneMatrix@@V?$allocator@UCPreTransposedBoneMatrix@@@std@@@std@@QAEXIABUCPreTransposedBoneMatrix@@@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00b54890 retail_asm/retail_asm 00b54e30 retail_asm/retail_asm 00b625e0 genuine/genuine 00b72180 genuine/genuine 00b751f0 genuine/genuine 00b77370 genuine/genuine 00be9920 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 7 same / 0 DIFF; vtgate2 / vtmi: see VTGATE2.txt.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 19, 'reproduced_leaf': 19, 'table_lines': 19}; missing pairs: 0.
- Tracker (main, fresh before): .
