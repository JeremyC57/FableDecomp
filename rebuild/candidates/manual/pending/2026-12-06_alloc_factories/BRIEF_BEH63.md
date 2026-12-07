# Agent BEH63 (2026-12-07): the 7 remaining tier-1 rows

You replace agent BEH62. Its two runs landed (`batches/2026-12-07_landing_beh62_*`): 0x009D8690 MicroThreadReturn and the 0x013CA894
PActiveScript respell (R56-4). Your worktree HEAD is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** This lane lands tier-1 rows; the def lane does naming. **7 are left**:
`$S/w23/tier1_left.tsv`, kept current.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH62.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH63`.
   - Workspace: `$S/w23/agentBEH63` (write only there).
   - Worktree: `$S/w23/wt_BEH63` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh62_uMT/README.md`**: rulings R62-1 / R62-2 and the tier-1 count. Also its AGENT_NOTES.md,
   HELD.tsv (BEH62's PerformAction census, and the blocker map), and NAME_FIXES.tsv; and the BEH61 record (`..._beh61_rM1`) for R61-1.
3. **`$S/w23/agentBEH62/`** (NOTES.md, tools/, runs/) and `$S/w23/agentBEH61/`, read-only. Copy what you use. Shared coordinator tools
   are in `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH62:
- R41-1.
- R52-1 with the Option S reading (R48-1, R57-1, R58-1).
- R56-1 / R56-2 / R56-3; R57-3 (grade parity at HEAD, or show HEAD's sources raise the same warning).
- T3: R55-1 / R57-4 re-key; R47-2 / R58-2 pull and restore.
- R58-3: `??_7` lines need a census.
- R59-1: a declaration added only because a header models members as raw bytes is debt, with a re-port line.
- **R61-1:** a pick-any copy that a file-wide pragma turns NEQ may be fixed by scoping the pragma to the leaf (DEF46 / R45-1 form). Label it
  `Fidelity: scaffolding`, and hand back a DEBT line and a re-port line.
- **R62-2:** a TU-static that several rows reference is declared `static` in each row (retail's declaration); VC7.1 emits it in C form.
- **pk against main HEAD:** run pk_all on each new-row object against the main repo's current bindings. For any NEQ copy, say whether a landed
  object already emits it symeq-identical.
- **Header set:** BEH62's. Before editing another header, check BRIEF_DEF53.md's set (CTCFishing.h is the def lane's), and say which in NOTES.
- **Addresses in shell:** compare as strings.
- **Derived lines:** `??_E` and `?v0N@` lines are not landed.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. DEF53 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md: landed-ready / held (reason) / not attempted, out of 7.
Stop when your context runs low.
1. **0x00902021 PerformAction**, from BEH62's census (HELD.tsv):
   - the `CAIStateGroup_ScriptingBase<CAIStateGroupBase>` template model;
   - the 0x008FE95B ctor (and 0x008FEF8B's third spelling), 0x00935160 CanFire (re-port), 0x009352B0;
   - the slot-0 `??_G` rows 0x008FEA25 / 0x008FEF9D;
   - the `??_7` census for 0x0128B044 (R58-3);
   - then the Alloc.
2. **The class-unit respells, then their Allocs:**
   - 0x0073A2E0 (0x008D7E60, 0x008D7320, 0x008C3260, 0x008C0C00);
   - 0x00742710 / 0x00744250 (BEH61's CarryingGoodsStand census: ctor 0x0073FCE0 onto `CModeStandBase`, plus the 0x00848730 caller);
   - 0x00744160.
3. **0x00900D9E MinionLeaveRegion:** more source variants of the 0x0091E4B0 port, or hold it with the model written.
4. **0x00EE9450 (R57-2):** establish 0x00CDD2F0's retail form and re-land it, then the row.
5. **Only after the 7:** the `PRIORITY beh63`, `beh62`, `beh61` and `beh60` naming lines.

## Gates and hand-back
As BRIEF_BEH62.
- Hand back new rows in the batch form, with screened DERIVED_TABLE_CHANGES_proposed.tsv, and ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, DEBT.tsv
  (if any), EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
