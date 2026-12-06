# Agent DEF20 (2026-12-06): the def lane after DEF19

You replace agent DEF19 (its s1-s6 / b1 landed, `batches/2026-12-06_landing_def19_*`; cp and three rows held; your worktree HEAD is the
later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF19.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF20`). Workspace
   `$S/w23/agentDEF20` (write only there); worktree `$S/w23/wt_DEF20` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def19_s1/README.md`** (rulings 1-3, the witness note, follow-ups) and its
   AGENT_NOTES.md.
3. **`$S/w23/agentDEF19/`** (NOTES.md, HELD.tsv, held/, runs/cp, gen/, x/), read-only: copy what you use. The coordinator's witness pass over
   the NUISystem ctor rows is in `$S/w23/land_def19/lc_wx/derive/SLOT_TABLE_CHANGES_1.tsv` (165 lines; slotscreen keeps 32). Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF19. Header set: DEF19's (DEF18's plus the NUISystem headers). Derived slot lines you hand back need a real witness: the landed row
whose object emits the `??_7` (run land_check post `--stages witness --rewitness-extra <ctor rows>` yourself, as the coordinator did for
DEF19). Measure EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. **Every** grade, compile and
land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Before editing a header not in your set, check it is
not in BRIEF_BEH24.md's set and say which in NOTES. BEH24 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x00537956 CList::ChangePosition** (its QAE binder onto 0x0052E9C0), then agentDEF19/runs/cp (0x0052E9C0, 0x0055B9F0) in the same
   unit, so 0x0052E9C0 goes straight to agree_pdb (ruling 1).
2. **The CComponent ctor rows 0x00532D90 / 0x005334A0 / 0x00533720** onto NUISystem_CComponent.h (their row-local model's VPAD placeholder
   virtuals `?p201` / `?p4` / `?p50` / `?p600001` / `?p701` / `?p710` / `?p211@CComponent` feed the `??_7` slots); then the slot lines it
   makes applicable, and 0x0052EEC0 / 0x00531BA0.
3. The held list rows (rulings 2-3): 0x00530F30 / 0x00531000 (STLport `list<CComponent*>` push_back / insert copies NEQ to 0x0042B6B8 /
   0x0042AB8A) and 0x0054E980 (`__find` copy); land only when each gained copy is EQ or already NEQ in a landed object (symeq census).
4. 0x0043F230 self + binder; 0x0067CF40's `??4CReactionMatchList` binder; campaign run 3; the Ego_d default path in
   NUISystem_CScrollingViewport.h; 0x0062A180.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing
order. End with a short report.
