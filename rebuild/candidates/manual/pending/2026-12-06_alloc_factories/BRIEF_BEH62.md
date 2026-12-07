# Agent BEH62 (2026-12-07): the 8 remaining tier-1 rows

You replace agent BEH61. Its five runs landed (`batches/2026-12-07_landing_beh61_*`): 3 new tier-1 rows (MeleeCombatNearby2, CalextestData,
JackOfBladesStage3) and 3 slot respells. Your worktree HEAD is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** This lane lands tier-1 rows; the def lane does naming. **8 are left**:
`$S/w23/tier1_left.tsv`, kept current.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH61.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH62`.
   - Workspace: `$S/w23/agentBEH62` (write only there).
   - Worktree: `$S/w23/wt_BEH62` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh61_rM1/README.md`**: ruling R61-1 and the tier-1 count. Also its AGENT_NOTES.md,
   HELD.tsv (the blocker map for every remaining row), DEBT.tsv and NAME_FIXES.tsv.
3. **`$S/w23/agentBEH61/`** (NOTES.md, tools/, runs/, census/) and `$S/w23/agentBEH60/`, read-only. Copy what you use. Shared coordinator tools
   are in `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH61:
- R41-1.
- R52-1 with the Option S reading (R48-1, R57-1, R58-1).
- R56-1 / R56-2 / R56-3; R57-3 (grade parity at HEAD, or show HEAD's sources raise the same warning).
- T3: R55-1 / R57-4 re-key; R47-2 / R58-2 pull and restore.
- R58-3: `??_7` lines need a census.
- R59-1: a declaration added only because a header models members as raw bytes is debt, with a re-port line.
- **R61-1:** a pick-any copy that a file-wide pragma turns NEQ may be fixed by scoping the pragma to the leaf (DEF46 / R45-1 form). Label it
  `Fidelity: scaffolding`, and hand back a DEBT line and a re-port line.
- **R56-4 is already ruled** (landing_beh56_uIS README): adopt Ego_d's `PActiveScript` for 0x013CA894 (one PDB, an S_LDATA32 static of
  lib_microthread.obj). It needs no further ruling. NAME_FIXES_QUEUE has the line (`PRIORITY beh60`).
- **Header set:** BEH61's. Before editing another header, check BRIEF_DEF52.md's set (CTCFishing.h is now the def lane's), and say which in NOTES.
- **Addresses in shell:** compare as strings.
- **Derived lines:** `??_E` and `?v0N@` lines are not landed.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. DEF52 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md: landed-ready / held (reason) / not attempted, out of 8.
Stop when your context runs low.
1. **0x009D8690 MicroThreadReturn (R56-4):** respell 0x013CA894's two landed spellings to `PActiveScript`, then the row.
2. **0x00902021 PerformAction:** the `CAIStateGroup_ScriptingBase<CAIStateGroupBase>` template model, the 0x008FE95B / 0x00935160 / 0x009352B0
   respells (BEH61's census in HELD.tsv), then the Alloc.
3. **The class-unit respells, then their Allocs:**
   - 0x0073A2E0 (0x008D7E60, 0x008D7320, 0x008C3260, 0x008C0C00);
   - 0x00742710 / 0x00744250;
   - 0x00744160.
4. **0x00900D9E MinionLeaveRegion:** more source variants of the 0x0091E4B0 port, or hold it with the model written.
5. **0x00EE9450 (R57-2):** establish 0x00CDD2F0's retail form and re-land it, then the row.
6. **Only after the 8:** the `PRIORITY beh62`, `beh61` and `beh60` naming lines.

## Gates and hand-back
As BRIEF_BEH61.
- Hand back new rows in the batch form, with screened DERIVED_TABLE_CHANGES_proposed.tsv, and ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, DEBT.tsv
  (if any), EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
