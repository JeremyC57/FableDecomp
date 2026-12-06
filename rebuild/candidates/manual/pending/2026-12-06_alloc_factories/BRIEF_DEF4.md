# Agent DEF4 (2026-12-06): the def lane after DEF3

You replace agent DEF3 (context ran out; its gps_pass22 run and b2 landed, commit dc8e58e686 = your worktree HEAD). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF2.md`, `BRIEF_DEF3.md` (this folder; `<YOU>` = `DEF4`). Workspace `$S/w23/agentDEF4` (write only
   there); worktree `$S/w23/wt_DEF4` (FABLE_ROOT, read-only; its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. Read-only, copy what you use: `$S/w23/agentDEF3/` (NOTES.md: the 0x013B8A98 census and the 24 remaining rows; held/; runs/showwarning;
   batches/b1; tools incl. objcheck2.py), and the earlier DEF agents' NOTES and tools.
3. `rebuild/candidates/manual/batches/2026-12-06_landing_def3_gps_pass22/README.md` (rulings RN-DEF3-1..4) and the other
   `2026-12-06_landing_def*` records; `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md`.

## Rulings you inherit
- **NF532-4** (land_check pk): a gained pick-any copy that reads NEQ at a table address holds the row, unless the copy is byte-identical,
  relocations included, to one a landed object already carries (RN-DEF6-1 / RN-DEF3-4: prove it by hashing the COMDAT in both objects).
  Run pk_all yourself on every object and compare against HEAD's before you hand back.
- **RN-W2B-1 / RN-DEF3-1:** a leaf-referenced NEQ copy holds a row even when HEAD has it.
- **RN-DEF3-3:** a spelling-only change on a row that grades HEADER_POLICY both before and after may land ("not worse").
- Table verbs are `add`, `delete`, `replace`, `rewitness`. Lines witnessed outside a run go in HAND_TABLE_CHANGES.tsv.
- Header sets as in BRIEF_DEF3. BEH6 runs at the same time (CCreatureAction*.h, CCombatAction*.h, CAIStateGroup*.h, CTCWife.h, script headers,
  CIntelligentPointer.h). R1 holds inline-ctor Allocs.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x013B8A98, the rest** (`PRIORITY def7`, DEF3 NOTES): (a) the RN-DEF3-3 run for 0x0041E6D3 / 0x00555CF0 / 0x005E41E0 / 0x00625A20 (DEF3
   prepared them in held/); (b) 0x0053A0A1 / 0x0053B321 / 0x00549440 with a form whose STLport copies read EQ (DEF3's HEADER_REQUESTS:
   declaration-only opt-ins); (c) the 13 whole-row ports off row-local models (0x0047E07F, 0x0047D78B incl. `g_UIList`, 0x0053673B, 0x005367F3,
   0x00536A30, 0x0053B7F0, 0x0053852B, 0x00587A41, 0x0041DA2D, 0x0053D200, 0x0053DDD0, 0x0056BE00, 0x00625ED0), smallest first, by unit.
   Each stand-in table line goes when its last emitter goes (old-spelling census).
2. **showwarning (0x0059DABB) + 0x0062B3F0:** a form with no new HasTC copy (the landed model 0x005ACEDA's HasTC is 56 bytes inlined; DEF3's
   form emits a 12-byte /Os copy calling bitset::test), then the run and the BEST AFTER batch.
3. **CWorld rows:** 0x006296B0 / 0x006297B0 (CCreatureAction_ThrowGameObject.h, landed) and 0x0062A7F0 (CCreatureAction_GiveItemToThing.h
   `_CTOR`, landed); check each header serves the row (do not edit BEH's headers; ask in HEADER_REQUESTS.tsv).
4. **Held tier-1b rows behind stand-in callees** (DEF t1b/HELD.tsv) and **the 6 unreached rows** (0099d5b0, 008f5d40, 008f5e00, 0056e974,
   00636b70, 0062cbb0).

Rules as in BRIEF_DEF3 (strict grades, relocation-symbol check, pk_all, hdrcheck2 `=same`; land_check pre run by you; no git; write only under
`$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS` exists). Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
