# run arccos (agent DEF74, 2026-12-09): GFastArcCosTable in six more rows (follow-up of glob1; hygiene, no table change)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 0 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at af5aa756af.
Rows (6; rowchk + bchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no B claim / B batch, T3 and claims as listed in evidence/ROWCHK.txt): 00a22590 00a9eb90 00aa3c50 00aa3390 00aa3560 00b05620.

| row | self (old = new) | change |
|---|---|---|
| 0x00A22590 | `?SetSlerp@CQuaternion@@QAEXABV1@0M@Z` | data respell (queue landB1120b17 line 11699): the row-local `g_ArcCosTable` at 0x013CB530 becomes the PDB `GFastArcCosTable` (?GFastArcCosTable@@3PAMA |
| 0x00A9EB90 | `?BlendAnimations@C3DAnimationManager@@AAEXPAVC3DKeyframe@@PBV2@KM@Z` | data respell (queue landB1120b17 line 11699): the row-local `g_ArcCosTable` at 0x013CB530 becomes the PDB `GFastArcCosTable` (?GFastArcCosTable@@3PAMA |
| 0x00AA3C50 | `?BlendWith@C3DKeyframe@@QAEXABV1@M@Z` | data respell (queue landB1120b17 line 11699): the row-local `g_ArcCosTable` at 0x013CB530 becomes the PDB `GFastArcCosTable` (?GFastArcCosTable@@3PAMA |
| 0x00AA3390 | `?CalculateSlerpWeights@CQuaternion@@SIXAAV1@ABV1@1M@Z` | data respell (queue landB1120b17 line 11699): the row-local `g_ArcCosTable` at 0x013CB530 becomes the PDB `GFastArcCosTable` (?GFastArcCosTable@@3PAMA |
| 0x00AA3560 | `?SetSlerpFromIdentity@CQuaternion@@QAEXABV1@M@Z` | data respell (queue landB1120b17 line 11699): the row-local `g_ArcCosTable` at 0x013CB530 becomes the PDB `GFastArcCosTable` (?GFastArcCosTable@@3PAMA |
| 0x00B05620 | `?GetInterpolatedOrientation@CParticle@NParticleEngine@@QBE?AVCQuaternion@@M@Z` | data respell (queue landB1120b17 line 11699): the row-local `g_ArcCosTable` at 0x013CB530 becomes the PDB `GFastArcCosTable` (?GFastArcCosTable@@3PAMA |

## What
0x013CB530 `g_ArcCosTable` -> `GFastArcCosTable` in six of the seven rows glob1 left (each row-local `extern float g_ArcCosTable[1026]`). No table line changes: the old spelling was never in the table (the witness stage counted it as a missing pair; relsym 6 problems at HEAD, 0 now), the new one is bound (witness 00a4d770).

## Evidence / inference
- Name: evidence/PDB_names.txt (S_PUB32 in Ego_r.pdb and FableWin.pdb; in the Ego_d carved set). Nothing inferred. Bytes unchanged.

## Not done / inherited
- 0x00B03CA0 (the seventh row) is NOT in this run: land_check pre holds it on T3 `pickany_d2inlS15 0x00B03CA0 debt`. It keeps `g_ArcCosTable` (its only remaining code user). Skipped, listed in HELD.tsv.
- No tracker move and no queue line changes state: 0x013CB530 already reads agree_pdb in the tracker (the old spelling had no table line) and line 11699 is a PRIORITY line already counted closed. This run is naming hygiene only (one address, one name in the sources).
- Census file: the "NOT A RUN ROW" code users in the worktree column are glob1's five rows (already respelled in main) and 00b03ca0.

## Table (TABLE_CHANGES, 0 lines: 0 deletes, 0 adds)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 6, new 6, after 6 of 6 rows. Strict: head 1, new 1; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 6 objects, 6 problems, 0 vftables unbound at the retail address`; new `relsym: 6 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 6 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00a22590 retail_asm/retail_asm 00a9eb90 retail_asm/retail_asm 00aa3c50 retail_asm/retail_asm 00aa3390 retail_asm/retail_asm 00aa3560 retail_asm/retail_asm 00b05620 retail_asm/retail_asm
- passchk: passchk: 0 bad; ppcheck: 6 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 4, 'reproduced': 4, 'reproduced_leaf': 4}; missing pairs: 0.
- Tracker (main, fresh before): .
