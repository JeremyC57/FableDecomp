# Agent BEH61 (2026-12-07): the 11 remaining tier-1 rows

You replace agent BEH60. Its fourteen runs landed (`batches/2026-12-07_landing_beh60_*`): 9 new tier-1 rows and 8 slot respells. Your worktree HEAD
is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** This lane lands tier-1 rows; the def lane does naming. **11 are left**:
`$S/w23/tier1_left.tsv`, kept current.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH60.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH61`.
   - Workspace: `$S/w23/agentBEH61` (write only there).
   - Worktree: `$S/w23/wt_BEH61` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh60_nK1/README.md`**: ruling R60-1 and the tier-1 count. Also its AGENT_NOTES.md (the
   blocker map), HELD.tsv, `held_nJ1/README.md` and NAME_FIXES.tsv.
3. **`$S/w23/agentBEH60/`** (NOTES.md, tools/, runs/, including runs/HELD_nJ1) and `$S/w23/agentBEH57/tools/aitri.py`, read-only. Copy what you use.
   Shared coordinator tools are in `$S/w23/tools/` (symeq.py among them).

## Rules you inherit
As BRIEF_BEH60:
- R41-1.
- R52-1 with the Option S reading (R48-1, R57-1, R58-1).
- R56-1 / R56-2 / R56-3, R57-3.
  - Strict-header parity: grade it at HEAD or show HEAD's sources raise the same warnings. Do not infer it.
- T3: R55-1 / R57-4 re-key; R47-2 / R58-2 pull and restore.
- R58-3: `??_7` lines need a census.
- R59-1: a declaration added only because a header models members as raw bytes is debt, with a re-port line.
- **Header set:** BEH60's. Before editing another header, check BRIEF_DEF51.md's set (or DEF52's, if one exists), and say which in NOTES.
- **Addresses in shell:** compare as strings.
- **Derived lines:** `??_E` and `?v0N@` lines are not landed.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. The def lane runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md: landed-ready / held (reason) / not attempted, out of 11.
Stop when your context runs low.
1. **0x009032BC (R60-1).** Compare the draft's gained `~vector<CIntelligentPointer<CThing>>` copy with symeq (relocations included) against
   every copy that landed objects already emit.
   - If one is identical, hand back runs/HELD_nJ1 as a batch, with a DEBT.tsv line (R42-2) naming that object and symbol.
   - If none is identical, try to port the shared STLport vector dtor model to the landed 0x004406D0 shape, with an includer census and no
     newly-NEQ object. Otherwise hold it with the model written.
2. **0x00902021 PerformAction and 0x0090236E MeleeCombatNearby2**, cheapest blocker first (the BEH60 / BEH59 blocker map).
3. **0x00900D9E MinionLeaveRegion.** Its slot row 0x0091E4B0 differs from HEAD in one register choice after GetAllRegionNodes; try the remaining
   source orders, or hold it with the model written.
4. **The class-unit respells, then their Allocs:**
   - 0x0073A2E0 (0x008C0C00, 0x008D7320);
   - 0x00742710 / 0x00744250;
   - 0x00744160.
5. **The rest:** 0x00EE9450 (R57-2), 0x00CD4A60, 0x009D8690 (R56-4).
6. **Only after the 11:** the `PRIORITY beh61` naming lines, then `PRIORITY beh60`.

## Gates and hand-back
As BRIEF_BEH60.
- Hand back new rows in the batch form, with screened DERIVED_TABLE_CHANGES_proposed.tsv, and ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, DEBT.tsv
  (if any), EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
