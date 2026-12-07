# Agent BEH60 (2026-12-07): the 20 remaining tier-1 rows

You replace agent BEH59. Its eight runs landed (`batches/2026-12-07_landing_beh59_*`): 10 new tier-1 rows and 8 slot respells. Your worktree
HEAD is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** This lane lands tier-1 rows; the def lane does naming. **20 are left**:
`$S/w23/tier1_left.tsv`, kept current.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH59.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH60`.
   - Workspace: `$S/w23/agentBEH60` (write only there).
   - Worktree: `$S/w23/wt_BEH60` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh59_nS1/README.md`**: R59-1 and the tier-1 count. Also its AGENT_NOTES.md (the
   blocker map for every remaining row), HELD.tsv and NAME_FIXES.tsv.
3. **`$S/w23/agentBEH59/`** (NOTES.md, tools/, runs/) and `$S/w23/agentBEH57/tools/aitri.py`, read-only. Copy what you use. Shared coordinator
   tools are in `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH59:
- R41-1.
- R52-1 with the Option S reading (R48-1, R57-1, R58-1).
- R56-1 / R56-2 / R56-3, R57-3.
- T3: R55-1 / R57-4 re-key; R47-2 / R58-2 pull and restore.
- R58-3: `??_7` lines need a census.
- **R59-1:** a declaration added only because a header models members as raw bytes is debt. Mark it so in the header comment, and hand back a
  re-port line for it; never call it retail's shape.
- **Header set:** BEH59's. Before editing another header, check BRIEF_DEF51.md's set, and say which in NOTES.
- **Addresses in shell:** compare as strings.
- **Derived lines:** `??_E` and `?v0N@` lines are not landed.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. DEF51 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md: landed-ready / held (reason) / not attempted, out of 20.
Stop when your context runs low.
1. **The CAIStateGroup rows BEH59 mapped but did not attempt**, cheapest blocker first: MinionKidGroupTag, MinionReactToNoise, BirdFlyToFood,
   CreatureGoUnderground, PerformAction, MeleeCombatNearby2, WorkAtSchool / TellStory.
2. **0x00900D9E MinionLeaveRegion.** Its slot row 0x0091E4B0 differs from HEAD in one register choice after GetAllRegionNodes; try the remaining
   source orders, or hold with the model written.
3. **The 4 base-model rows:** 0x00902180, 0x00902D95, 0x00902C83, 0x009032BC.
4. **The class-unit respells, then their Allocs:**
   - 0x0073A2E0 (0x008C0C00, 0x008D7320);
   - 0x00742710 / 0x00744250;
   - 0x00744160.
5. **The rest:** 0x00EE9450 (R57-2), 0x00CD4A60, 0x009D8690 (R56-4).
6. **Only after the 20:** the `PRIORITY beh60` naming lines.

## Gates and hand-back
As BRIEF_BEH59.
- Hand back new rows in the batch form, with screened DERIVED_TABLE_CHANGES_proposed.tsv, and ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
