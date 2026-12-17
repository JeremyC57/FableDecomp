# Agent C (PLAN5 lane C) pause state, 2026-12-17

## Committed
| kit | commit | rows | moves | gate |
|---|---|---|---|---|
| tools round (R7FIX replay + clang pilot) | (reported, no commit) | - | 0 | replay reproduced R7FIX build tail exactly |
| P5C_TOOLS_FS | 23169c1ed0 (landed e697ef7074) | 0 | 0 (tools) | n/a; scanner + rebuild/oracles/file_statics.tsv |
| P5C_EP_1 | 05816006b7 | 140 (70 pairs) | 140: 70 datum split_unknown->agree_descriptive, 70 thunk split_unknown->standin | KIT_P5C_EP_1_GATES_PASS at e697ef7074 |

## Deferred out of P5C_EP_1 (kept in $S/p4c/kits_deferred/)
- 01229b40 (_$E3 thin row of 0121ef70, datum 013badd8 `_$S2`): waits for the coordinator's per-TU shared-name tracker rule (pull first). Lines + stage in kits_deferred/01229b40.
- 0122a680 GSystemManager pair (init 01223ff0, datum 013ca618): init row grades HEADER_POLICY; retype 01223ff0 onto engine/CSystemManager.h first. Also deletes ?Invoke_009a5800 table line (009a5800 -> agree_pdb). T3_ADD line in P5C_EP_1.
- 01229ba8 STrapCycle pair (init 0121f074, datum 013bae00): step 6b strong clash, init file defines ?InitialiseContinuousPlay@CTCMeleeTrap@@AAEXXZ (self of 00788198). T3_ADD line.

## Open questions with the coordinator (await answers)
1. FILE_STATIC ruling 2: VC7.1 emits `_X` (scl 3) for file statics (probe $S/p4c/rd/t/m.cpp), not `?X@@3MB`. Proposed: tracker treats `_X` as PDB name when X in file_statics.tsv; kit then only deletes descriptive lines.
2. mult_to_stay_off_table: Ego_r says function-local (all 3), FableWin says module scope for 01383c94 / 0138927c and block-local in DealCard for 01383c98. Which PDB does TLC follow? Also P5C_TOOLS_FS README's "all 3 function-local" is Ego_r-only (correct in next README).
3. `__real@` literals: tracker grades agree_unverified, decisions_check has no basis; asked for a compiler rule.

## Queue ($S/p4c/QUEUE.txt has details)
- P5C_RD_1 (ruling 2 .rdata literals): 0x0128F608=__real@40c90fdb, 0x0122DEDC=__real@00000000, 0x01238E00=__real@3b360b61.
  16 binders (census): 004df485/492/499, 0089d340, 00878b60, 00878ce0, 00b314e0, 00b4ac10, 00c0b4c0, 00c0b510, 00c25ea0,
  00c25f00, 00c2d520, 00c38510, 00c3a7d0, 00c3a8f0, 00c45940 (list $S/p4c/rd/binders_cache.txt) + header libpk/CFader.h (static const kTwoPi;
  14 includers + engine/CAmbientCube.h) -> respell_batch --headers. Probe: 004df485 with `return 0.0f;` emits fld [__real@00000000] (objeq).
  Risk: 00b314e0 / 00b4ac10 constant folding. Edit recipe for 7 rows was a python block (redo; wt_p4c2 was reset).
- P5C_EP_2: three-move pairs (11 ANCHORED_EGOR+FABLEWIN with exact PDB spellings, ~11 split_fixable datums) by TU, parents first ($S/p4c/ep/anch_cand.tsv, einit_routes.tsv).
- 0x00857F30 respell (binder 0x0066A690 -> ??0CCombatActionBase; A's P4A_MIX15 README LEFT); header collision -> coordinator.
- B7: 0x012B37FC -> ??_7PKCFailedAllocationHandler@@6B@ + DESCRIPTIVE basis style:libpk-PKC-prefix; respell binders 00C21DC0, 00C287E0, 00C28AE0, 00C21D80. Check reloc_bindings before any B7 vftable target.
- Then rest of C3/D3, B7, header rounds (CDefinitionManager first), Phase P.

## Lessons
- grep every drv / census run for non-MATCH (flake rule).
- decisions_check needs a header line; basis `compiler` for _$E/_$S (fixed 2d2ad2dd7e).
- A kit must not push a record backward: check dry-run MOVE lines for any move to a worse status (0121f7a0 case).
- Owner rows are regraded under strict headers: an init row with a local class model where a shared header exists stops step 4.
- Thin rows include the whole initializer file: any strong out-of-line definition there clashes at 6b.
- Commit through $S/p4c/commit2.sh (worktree wt_p4c2) so a commit never resets the gate worktree wt_p4c1; it resets wt_p4c2.
- Wine cl.exe compiles need the lane's INCLUDE (CRT); a bare cl run on a row with <stddef.h> hangs/fails - use dry1.sh instead.
- census cache: use grep -r (a glob over 58k files overflows silently).
