# Agent BEH59 (2026-12-07): the 30 remaining tier-1 rows

You replace agent BEH58. Its six runs landed (`batches/2026-12-07_landing_beh58_*`): 7 new tier-1 rows, plus 1 slot respell and 4 ctor
respells. Your worktree HEAD is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** This lane lands tier-1 rows; the def lane does naming. **30 are left**:
`$S/w23/tier1_left.tsv`, kept current.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH58.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH59`.
   - Workspace: `$S/w23/agentBEH59` (write only there).
   - Worktree: `$S/w23/wt_BEH59` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh58_nG1/README.md`**: rulings R58-1 to R58-3 and the tier-1 count with the
   blocker map. Also its AGENT_NOTES.md, HELD.tsv and NAME_FIXES.tsv.
3. **`$S/w23/agentBEH58/`** (NOTES.md, tools/, the rG1 / nG1 recipe), read-only, and `$S/w23/agentBEH57/tools/` (aitri.py). Copy what you use.
   Shared coordinator tools are in `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH58:
- R41-1.
- R52-1 with the Option S reading (R48-1, R57-1, R58-1: rows of one retail compiland may fail a link with each other).
- R56-1 (vtnortti), R56-2 (the new-row batch form), R56-3 (callee respells inside the run), R57-3 (narrow respells).
- R55-1 / R57-4 (T3 re-key). R47-2 / R58-2: a T3 line that asks for a later port can be pulled for the land and restored unchanged; say which.
- R58-3: a `??_7` binding needs a census showing no landed object defines that table.
- **Header set:** BEH58's. Before editing another header, check BRIEF_DEF50.md's set, and say which in NOTES.
- **Addresses in shell:** compare as strings.
- **Derived lines:** `??_E` and `?v00@` lines are not landed.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. DEF50 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md: landed-ready / held (reason) / not attempted, out of 30.
Stop when your context runs low.
1. **The 19 slot-blocked CAIStateGroup rows**, cheapest blocker first, each as an rG1-style slot respell then an nG1-style Alloc batch:
   - access, const or parameter-only slot rows: 0x0094C850, 0x0092B3E0, 0x00953FE0, the pair 0x0093D720 + 0x008FF9A0;
   - 0x009429C0 (long → bool);
   - the stand-in class / free-function slot rows;
   - 0x009552C0 / 0x00970DF0 (read their PDB names first).
2. **The 4 CAIStateGroup rows blocked by base models or NF532-4:** 0x00902180, 0x00902D95, 0x00902C83, 0x009032BC.
3. **Class-unit respells, then their Allocs:**
   - 0x0073A2E0 JackOfBladesFlash (second caller 0x008C0C00, SetTarget 0x008D7320);
   - 0x00742710 / 0x00744250;
   - 0x00744160 (through 0x00744040's stand-in, the only binder of 0x008EAC40).
4. **The rest:**
   - 0x00EE9450 DebugCycle with 0x00CDD2F0 (R57-2: retail form first);
   - 0x00CD4A60 CalextestData;
   - 0x009D8690 MicroThreadReturn (R56-4: PActiveScript at 0x013CA894 from the Ego_d record).
5. **Only after the 30:** the `PRIORITY beh59` naming lines (0x00743D10, 0x0090CA60, the script vftables with their census).

## Gates and hand-back
As BRIEF_BEH58.
- Hand back new rows in the batch form and ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
