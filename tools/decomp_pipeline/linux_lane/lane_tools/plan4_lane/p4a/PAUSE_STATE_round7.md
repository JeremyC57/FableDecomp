# PLAN4 agent A: state, round 7 (2026-12-16; in progress)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round6.md .. _round2.
Worktree: $S/wt_p4a7. `gate7.sh` and `vft2/env7.sh` point at it.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_MIX1 | ac4ced0eac | PASS on 70f1f0ce9f (run 1) | 8 (all rtti_identified -> agree_pdb) | committed; reported to main; the coordinator lands it |

- Rows: thin ??_G 0x0098C390 (parent 0x00987D50) and 0x00BDF740 (parent 0x00BDD6B0, an owner changed in place: no user-declared destructor, CBaseClassNonCopyable.h);
  GetCameraManager 0x0069E1D0 / 0x0069E1E0 and the CAIGameCameraBase pair 0x006970B0 / 0x006970C0 (nf324); 0x00B28B60; 0x00BA8070 (header opt-in
  FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETMESHEFFECT, claim granted). Strike nf324 x2 after landing.
- Lane: ports `mix1/new/`, `mix1/stage.py WT KD`, `mix1/cmpall.sh LIST`; kit copy `P4A_MIX1/`; gate log `g_mix1_1.log`; dry `dry_mix1.log`.

## P4A_C7A (in progress; probes only, nothing staged)
Ruling R11 (coordinator, this round): tier A = name-blind placement in both PDBs; tier B (one PDB places, the other silent) needs ONE independent
check, (a) VSLOT or (b) CALLMATCH (the R8 caller match); tier B with neither is not built (dry-run ONE with a descriptive_names line, then one T3
family line if the tracker still reads agree_pdb); contradicts -> identity list. Headers: keep HEAD row-local models (HDR_AS_HEAD); a free stand-in
with a shared header -> guarded add-only declaration, claims batched, one kit per header. Threshold: closed over tier-A rows opened (E3 basis).
Keep 0x008CCBD0 out (unless its stack bytes tell it from 0x008CCC10). The C7A kit carries ONE T3_ADD identity line naming 0x00988320, 0x00988600,
0x009886C0 and the CShaderRenderManager.h line-560 comment (SetFogColour trio).

Scripts (run from $S/p4a/c7; W defaults to $S/wt_p4a7, so recreate the worktree first):
- `table2b.py FAMILY OUT`: name-blind placement per hint (`egor_order` / `fablewin_order` = PLACED / silent:<why> / ambiguous / contradicts:<proc>),
  conflicts column, tiers A / B / C / X. (`table2.py` is the older hint-first version: superseded.)
- `callmatch.py PROOF OUT`: adds `independent_check` (VSLOT / CALLMATCH caller pos) for tier B; needs $S/pdb/debug tlc/FableWin.exe and ego_r.exe.
- Outputs: `c7_proof_r11.tsv`, `f1_proof_r11.tsv`; `C7A_TWO_SOURCE.tsv` = the 39 buildable C7 lines (4 A + 35 B with a check) on 40 addresses
  less 0x008CCBD0 and the SetFogColour trio.
- Sizing (per address, best tier): C7 400: A 4 (1 with a conflict), B+check 35, B alone 28, X 22, C 311. F1 611: A 9, B+check 63, B alone 72, X 26, C 441.

Ports probed EQ (in `c7a/new/`, list `c7a/p.list`, `c7a/cmpall.sh LIST`), not staged:
- 0x00B918B0 ?MovePrimitivesTo@CEngineSceneGridCell@@AAEXAAV1@@Z (self, local model kept) + binder 0x00B91F00 (callee private + friend).
- 0x00A5D7A0 ?Uninitialise@CShaderResource@@AAEXXZ (self; local CShaderResource kept, struct S gone) + binder 0x0098A7A0 (callee private + friend;
  its bare `// Leaf: Uninitialise` completed).
- Tables for both: reloc_bindings replaces `?Uninitialise@CShaderResource@@QAEXXZ` 00a5d7a0 (witness 0098a7a0) and
  `?MovePrimitivesTo@CEngineSceneGridCell@@QAEXAAV1@@Z` 00b918b0 (witness 00b91f00) by the AAE spellings.
- Sizeof trio 0x009FD8D0 / 0x009F8A20 / 0x009F8380 probed EQ too, but 0x009FD8D0 is tier B with no independent check: NOT buildable under R11.
- Next rows to port (2 files each, B+CALLMATCH or A): 0x00A77540 (self is CPositionList_00a77540::ContainsPosition(C3DVector): check the body
  reads X/Y only before taking C2DVector), 0x00B4A670 (free stand-in; check CEnginePrimitiveRenderer2D.h for a declaration -> claim), 0x009D4AB0,
  0x00993F60 (A), 0x00BF67F0 (A), 0x009F16F0, 0x00BAA6A0, 0x00A030D0, 0x00B842D0 / 0x00B84320 / 0x00B84400 (one binder 0x00B849F0).

## Exact next step
- P4A_C7A: port about 8 more rows from C7A_TWO_SOURCE.tsv (list above), stage with the MIX1 stage.py pattern (copy and edit `mix1/stage.py`),
  add the SetFogColour T3_ADD line, dry run, gate with `gate7.sh` (sed it to the new worktree), README with the R11 tier and check per row.
