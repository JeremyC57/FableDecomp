# Agent DEF6 (2026-12-06): the def lane's last tier-1 / 1b rows

You replace agent DEF5 (context ran out; its 104 R1 rows and the R5 unit landed, commit 36c8480510 = your worktree HEAD). The def pool is done
except one row; 19 tier-1b rows in the def header set remain. Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF4.md`, `BRIEF_DEF5.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF6`). Workspace
   `$S/w23/agentDEF6` (write only there); worktree `$S/w23/wt_DEF6` (FABLE_ROOT, read-only).
2. Read-only, copy what you use: `$S/w23/agentDEF5/` (NOTES.md, gen/: cl1.sh needs an absolute out dir, vtcheck.py, relsym.py, ctor0.sh),
   `$S/w23/agentDEF4/` and `$S/w23/agentDEF3/` (the 0x013B8A98 census and held/), `$S/w23/agentDEF/t1b/` (HELD.tsv, R5_TRIAGE.tsv).
3. Records `rebuild/candidates/manual/batches/2026-12-06_landing_def*` (rulings; DEF5's: `2026-12-06_landing_def5_thingnoise/README.md`).

## Rules you inherit
R1 (implicit form where both PDBs say compiler-generated; `_IMPLICIT_MEMBERS` may hide all four compiler-generated special members);
NF532-4 with the byte-identity waiver; RN-W2B-1 / RN-DEF3-1 / RN-DEF4-1 (a leaf-referenced NEQ copy holds a row, also a spelling-only change);
R-WFB1-AMBIG; table verbs `add` / `delete` / `replace` / `rewitness`, HAND lines for outside witnesses. BEH8 runs at the same time (behaviour
headers); do not edit them.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The 19 def-set tier-1b rows:** 0x00404C70, 0x00432E00, 0x00433080, 0x0056E974 CancelUndoStat, 0x008F5D40 HLCStrawDummy, 0x00636B70,
   0x0062CBB0, and the CWorld rows held behind stand-in callees: 0x0062A050 / 0x0062C570 (CPlayerGui +0xF6 / +0xFD, add-only), 0x0062A180,
   0x0062AA70 / 0x0062AB00 (stand-in 0x00746EB0), 0x0062AE50, 0x0062B5B0, 0x0062B8E0, 0x0062BB70, 0x0062CA20, 0x0062D190, 0x0062D3D0 (stand-ins
   at 0x005CC091 and others: respell runs first where the stand-in is in your set; else NAME_FIXES / HEADER_REQUESTS).
2. **0x0045D613 CHeroPostcardGeneratorDef::Alloc** (packed vector members after a 0x39-byte parent: DEF5 NOTES).
3. **0x013B8A98, the rest** (`PRIORITY def7`; DEF3 / DEF4 NOTES) and 0x013B8AAC (`PRIORITY def8`).
4. **R1 follow-up (def side):** move landed def opt-ins that declare a compiler-generated default ctor (`// R1:` markers, R1_OPTIN_LIST.tsv)
   to the implicit form where the bytes still match, as runs over each header's landed includers.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vftable check for inline rows; hdrcheck2
`=same`. land_check pre run by you; no git; write only under `$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS` exists. Hand
back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
