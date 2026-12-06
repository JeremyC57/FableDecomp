# Agent DEF8 (2026-12-06): the def lane after DEF7

You replace agent DEF7 (its cuiicons / actz runs and b1 landed, `batches/2026-12-06_landing_def7_{cuiicons,b1,actz}`; your worktree HEAD is
that commit). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF7.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF8`). Workspace
   `$S/w23/agentDEF8` (write only there); worktree `$S/w23/wt_DEF8` (FABLE_ROOT, read-only; its manifest carries the unlanded rows).
2. **`$S/w23/agentDEF7/`** (NOTES.md, HELD.tsv, gen/ incl. sbs.py, runs/ as the run format), read-only: copy what you use.
3. **`rebuild/candidates/manual/batches/2026-12-06_landing_def7_b1/README.md`** (rulings 1-2 on DEF7's questions).

## Rules you inherit
As BRIEF_DEF7 (R1, NF532-4, RN-W2B-1, R-WFB1-AMBIG, R524-1, ruling 9, one PDB set = proven, T3-named rows held), plus DEF7 rulings 1-2:
`?A0x` hashes normalise for ruling 9 (use the exe's RTTI hash in spellings); a ctor / dtor port is one run with all its binders and table
lines. The six BEH-set headers stay granted to the def lane (BRIEF_DEF7); BEH10 runs at the same time. **Every** grade, compile and
land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Respell runs carry EXPECTED_MOVES.tsv from a `naming_status --dump-rec` of your
worktree, and you run `land_check pre` yourself.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The rest of `PRIORITY def9`** as whole units: 0x0062E9B0 (with its Clone 0x0062F380 / `??_G` 0x0062EB00), 0x0069FFD0 (binders
   0x006DD980 / 0x007ECE60 / 0x007EDCD0), 0x005CC091 (binders 0x006DF970 / 0x008CD820 + table `replace` QAE -> UAE), 0x0085C190, 0x006290E0;
   `PRIORITY def10` 0x007EA290, 0x0069EF80, and 0x004303F0 (verify the owner first). Then the CWorld rows they unblock (0x0062CA20,
   0x0062D190, 0x0062D3D0, 0x0062BB70, 0x0062B8E0, 0x0062B5B0; 0x0062AE50 if a third form fixes its register allocation) as BEST AFTER batches.
2. **0x0062CBB0**; then **0x00404C70** with its DXUT ImeUi callees 0x00CB48A0 / 0x00CB3570 (SDK names and signatures, C++ rows; DEF6 ruling 2).
3. 0x0062A180, 0x0062AA70 / 0x0062AB00; then **0x013B8A98 / 0x013B8AAC** (`PRIORITY def7` / `def8`) and the R1 follow-up (def side).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the every-`??_7` vftable gate; hdrcheck2
`=same`. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, and say which batches land after which runs. End with a short report.
