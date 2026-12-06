# Agent DEF5 (2026-12-06): the def lane after DEF4, with R1 ruled

You replace agent DEF4 (context ran out; its runs and 7 rows landed, commit 82b7bd14e9 = your worktree HEAD). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF3.md`, `BRIEF_DEF4.md` (this folder; `<YOU>` = `DEF5`). Workspace `$S/w23/agentDEF5` (write only
   there); worktree `$S/w23/wt_DEF5` (FABLE_ROOT, read-only; its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. **`README.md` here, section "R1 ruled"** (owner, 2026-12-06: "do them the way retail does if possible").
3. Read-only, copy what you use: `$S/w23/agentDEF4/` (NOTES.md, gen/comdathash.py, runs/gps_hp_lr), `$S/w23/agentDEF3/` (NOTES: the 0x013B8A98
   census, held/), `$S/w23/agentDEF/` (NOTES: R1 / R3 / R5 data, the inline-row recipe), and the other DEF agents' tools.
4. Records `rebuild/candidates/manual/batches/2026-12-06_landing_def*` (rulings; DEF4's: `2026-12-06_landing_def4_showwarning/README.md`;
   R1 data: `2026-12-06_landing_def2/R1_CTOR_FLAGS.tsv` and `R1_OPTIN_LIST.tsv`).

## Rules you inherit
- **R1:** where both PDBs mark a class's default ctor compiler-generated, declare no ctor (an `inline` Alloc models the inlined ctor through the
  shared header's members: base ctor call, vtable store, member stores in retail order); where retail declares it, declare it with the PDB
  access. If the implicit form cannot reproduce the bytes after two honest attempts, hold the row with the diff.
- **NF532-4:** a gained NEQ pick-any copy at a table address holds a row unless byte-identical, relocations included, to one a landed object
  already carries (hash both COMDATs; compare against same-TU landed objects). **RN-W2B-1 / RN-DEF3-1 / RN-DEF4-1:** a leaf-referenced NEQ copy
  holds a row even when HEAD has it, also for a spelling-only change. R-WFB1-AMBIG: an equal-length EQ_AMBIG copy is an EQ read.
- Table verbs `add` / `delete` / `replace` / `rewitness`; lines witnessed outside a run go in HAND_TABLE_CHANGES.tsv.
- Header sets as in BRIEF_DEF3 / BRIEF_DEF4. BEH7 runs at the same time (CCreatureAction*, CCombatAction*, CAIStateGroup*, CTCWife, CThing*.h
  but not *Def.h, script headers, CIntelligentPointer.h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **R1-released def rows:** the `inline` rows of POOL_DEF.tsv (93), R3's 11 classes (DEF NOTES), R5 0x0045C5C1 CThingNoiseDef::Alloc (in the
   implicit-ctor form, as the thin include row of the landed unit 0x0045C5F6 if that is the form). Smallest first; a pilot batch of 5, then
   batches of about 15.
2. **0x013B8A98, the rest:** 0x0053A0A1 / 0x0053B321 / 0x00549440 and gps_hp_lr (0x0041E6D3, 0x00555CF0) need forms whose STLport copies read EQ
   (DEF3's declaration-only opt-in request); the 13 whole-row ports (BRIEF_DEF4 item 1c) by unit, with 0x013B8AAC (`PRIORITY def8`,
   CScrollingViewport::PViewportListeningToMouse) where a port touches it.
3. **The rest of the def tier-1b rows:** 0x008F5D40 HLCStrawDummy, 0x0056E974 CancelUndoStat, 0x00636B70, 0x0062CBB0, and the held rows behind
   stand-in callees (DEF t1b/HELD.tsv).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD; hdrcheck2 `=same`. land_check pre run by
you; no git; write only under `$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS` exists. Hand back per run and per batch with
NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
