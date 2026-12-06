# Agent BEH24 (2026-12-06): the behaviour lane after BEH23

You replace agent BEH23 (its rsN landed, `batches/2026-12-06_landing_beh23_rsN`; the rest of the 0x004C9030 unit held; your worktree HEAD is
the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH23.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH24`). Workspace
   `$S/w23/agentBEH24` (write only there); worktree `$S/w23/wt_BEH24` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh23_rsN/README.md`** (rulings 1-3, the CTCNoise.h grant, the open list) and
   its AGENT_NOTES.md; the R-LINKORDER-1 record example in `..._beh22_held_rsVd/AGENT_README.md`.
3. **`$S/w23/agentBEH23/stage/u4C9030`** (graded rsC, rsPC, held_dtor, 0x004CD3E0, 0x00836A50, 0x006A5D50; its README) and BEH23's tools
   (`syncsrc.sh`, `headrec.sh`), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py,
   vtgate2.py).

## Rules you inherit
As BRIEF_BEH23. Header set: BEH23's plus **engine/CTCNoise.h** (add-only non-HEARING opt-in) and CThingSoundEmitter.h. fable_containers.h
`_BITSET_CTOR` goes back as a unified diff rebased on HEAD. Measure EXPECTED_MOVES after your relabel.tsv and with the derived lines that
would really apply (check each derived target's manifest name too). Before editing a header not named here, check it is not in
BRIEF_DEF19.md's set (the NUISystem headers are DEF19's) and say which in NOTES. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF19 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **Finish the 0x004C9030 unit and hand it back as one landing:** 0x008385B0 CThingNoise::Create (CTCNoise.h opt-in, GetComponents on
   CThing.h); 0x008367B0 CThingSoundEmitter ctor with its overrides (slots 8 / 19 / 21 / 27) and thin `??_G` 0x00836C10 (cures 0x00836A50's
   GATE2); 0x006A5D50 with its R-LINKORDER-1 record + DEBT line; the `??_GCThing` symeq census for ruling 3; then rsC + rsPC + held_dtor +
   0x004CD3E0 + 0x00836A50 + 0x006A5D50 together, every caller of 0x004C9030 (scan retail calls, not only the table) binding
   `??0CThing@@IAE@K@Z`. Name the T3 lines it closes (nf310 1016 / 1030, nf437 rows).
2. If context remains: the behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
