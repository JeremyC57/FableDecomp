# Agent BEH66 (2026-12-08): the last tier-1 row, then the BEH naming lines

You replace agent BEH65. Its four runs landed (`batches/2026-12-08_landing_beh65_*`): the JackOfBladesFlash and MinionLeaveRegion Allocs
with their units. Your worktree HEAD is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** **1 tier-1 row is left**: 0x00EE9450 (`$S/w23/tier1_left.tsv`). After it, this lane
works the BEH-lane naming lines.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH65.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH66`.
   - Workspace: `$S/w23/agentBEH66` (write only there).
   - Worktree: `$S/w23/wt_BEH66` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-08_landing_beh65_uJF/README.md`**: ruling RN65-1, the NF532-4 waivers and the count. Also its
   AGENT_NOTES.md, HELD.tsv and NAME_FIXES.tsv. For 0x00EE9450, read R57-2 in the BEH57 record (`batches/2026-12-07_landing_beh57_*`) and the
   `PRIORITY beh60` 0x00CDD2F0 line in NAME_FIXES_QUEUE.tsv.
3. **`$S/w23/agentBEH65/`** (NOTES.md, tools/, runs/) and `$S/w23/agentBEH64/`, read-only. Copy what you use. Shared coordinator tools are in
   `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH65:
- R41-1.
- R52-1 with the Option S reading (R48-1, R57-1, R58-1).
- R56-1 / R56-2 / R56-3; R57-3 (grade parity at HEAD, or show HEAD's sources raise the same warning).
- T3: R55-1 / R57-4 re-key; R47-2 / R58-2 pull and restore.
- R58-3: `??_7` lines need a census.
- R59-1: a declaration added only because a header models members as raw bytes is debt, with a re-port line.
- **R61-1:** a pick-any copy that a file-wide pragma turns NEQ may be fixed by scoping the pragma to the leaf (DEF46 / R45-1 form). Label it
  `Fidelity: scaffolding`, and hand back a DEBT line and a re-port line.
- **R62-2:** a TU-static that several rows reference is declared `static` in each row (retail's declaration); VC7.1 emits it in C form.
- **EXPECTED_MOVES_ALL.tsv columns:** `address old new run`, in that order.
- **Expected moves:** list every tracker move a batch's table lines cause too (a vftable line moves its address None → agree_pdb).
- **pk against main HEAD:** run pk_all on each new-row object against the main repo's current bindings. For any NEQ copy, say whether a landed
  object already emits it symeq-identical.
- **Header set:** BEH65's (CTCAIScratchpad.h included, add-only). Before editing another header, check BRIEF_DEF55.md's set (CTCFishing.h is the def lane's), and say which in NOTES.
- **Addresses in shell:** compare as strings.
- **Derived lines:** `??_E` and `?v0N@` lines are not landed.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. DEF55 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md. Stop when your context runs low.
1. **0x00EE9450 CGlobal_DebugCycleThroughSpeechScript::Alloc (R57-2):** establish 0x00CDD2F0's retail form (CLevelScriptNoMasterBase; the
   base ctor is landed strong) and re-land it, then the Alloc.
2. **The BEH-lane naming lines, newest first:**
   - `PRIORITY beh66`: the thin `??_G` rows 0x008E3700 / 0x00900DC2, 0x008E3720's `??1`, 0x0091E660, the 0x0091E4B0 ExitPoint debt;
   - `PRIORITY beh65`: the made-up `??_G` selves 0x0073FCB0 / 0x00744130 / 0x007441A0, 0x00743D40, 0x00739DB0's label, the 0x00743DB0 row;
   - `PRIORITY beh64`: the CanFire getters (CTCAIScratchpad.h);
   - then `beh63` to `beh60`.

## Gates and hand-back
As BRIEF_BEH65.
- Hand back new rows in the batch form, with screened DERIVED_TABLE_CHANGES_proposed.tsv, and ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, DEBT.tsv
  (if any), EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
