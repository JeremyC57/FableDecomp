# Agent DEF17 (2026-12-06): the def lane after DEF16

You replace agent DEF16 (its d17 landed, `batches/2026-12-06_landing_def16_d17`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF16.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF17`). Workspace
   `$S/w23/agentDEF17` (write only there); worktree `$S/w23/wt_DEF17` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def16_d17/README.md`** (rulings 1-2) and its AGENT_NOTES.md (recipes; use
   cmpfn.sh or a grade, never the filtered cmpfull.sh); DEF15's record for the 0x0062CBB0 decode and the 0x013B8A98 plan.
3. **`$S/w23/agentDEF16/`** (NOTES.md, HELD.tsv, **held/0067bfb0**, gen/) and DEF15's, read-only: copy what you use. Shared coordinator
   tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF16. Header set: DEF16's plus **stlport/fable_containers.h for one add-only `_List_base` ctor opt-in only** (BEH20 holds a
separate add-only `_BITSET_CTOR` block in that file: hand back your block as a unified diff against the main tree too, never only a whole-file
copy). Before editing any other header not in your set, check it is not in BRIEF_BEH20.md's set and say which in NOTES. **Every** grade,
compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH20 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY def18`:** 0x0067BFB0 with the granted `_List_base` opt-in; 0x0040EFB0's made-up self to its PDB spelling; 0x004AB420
   `~_List_base<CReactionMatch*>` (descriptive line for the element type if still one source).
2. **The unlanded CWorld tier-1b rows** (new rows): 0x0062A180, 0x0062AE50, 0x0062B8E0, 0x0062BB70, 0x0062D190 (read its old HELD notes
   first), 0x0062CBB0 (DEF15's decode; CThing-family needs go in HEADER_REQUESTS).
3. **0x013B8A98 / 0x013B8AAC campaign, run 1:** the emitter census (which spelling each landed emitter emits).
4. If context remains: small tier-1b quest-script rows from `$S/w23/t1b_unlanded.tsv`, smallest first, none over 1,500 bytes.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7`; hdrcheck2 `=same`
plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand back per
run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short
report.
