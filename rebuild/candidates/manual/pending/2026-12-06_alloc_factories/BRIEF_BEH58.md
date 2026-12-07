# Agent BEH58 (2026-12-07): the 37 remaining tier-1 rows

You replace agent BEH57. Its six runs landed (`batches/2026-12-07_landing_beh57_*`): 17 new tier-1 rows and 9 callee-ctor respells. Your
worktree HEAD is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** This lane lands tier-1 rows; the def lane does naming. **37 are left**:
`$S/w23/tier1_left.tsv`, kept current.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH57.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH58`.
   - Workspace: `$S/w23/agentBEH58` (write only there).
   - Worktree: `$S/w23/wt_BEH58` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh57_nB1/README.md`**: rulings R57-1 to R57-4 and the tier-1 count. Also its
   AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv and DERIVED_skipped.tsv.
3. **`$S/w23/agentBEH57/`**, read-only: NOTES.md, held/, tools/ (aitri.py, the fixed witsim.sh / trksim2.sh, build_batch.py). Copy what you use.
   Shared coordinator tools are in `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH57: R41-1, R52-1 with the Option S reading (R48-1, R57-1), R56-1 (vtnortti for no-RTTI classes), R56-2 (new-row recipe; batch form),
R56-3 (respell callee ctors inside the run), R57-3 (narrow respells OK when strict-header state is unchanged), R55-1 / R57-4 (T3 re-key).
- **Header set:** BEH57's (the NScript, NCreatureMode and CAIStateGroup headers).
  - Before editing another header, check BRIEF_DEF50.md's set, and say which in NOTES.
- **Addresses in shell:** compare them as strings, never with awk's `==` (GOTCHAS, BEH57).
- **Derived lines:** `??_E` and `?v00@` lines are not landed. A `??_7` line needs an R41-1 census first.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
  DEF50 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md: landed-ready / held (reason) / not attempted, out of 37.
Stop when your context runs low.
1. **The 25 CAIStateGroup rows.** BEH57's `tools/aitri.py` found each blocked by a vftable slot bound to a stand-in spelling. Group them by the
   blocking slot, port or respell those landed slot rows in land_scripted runs (R41-1 census), then land the Allocs in the landing beh39 pP form.
2. **The NCreatureMode rows.**
   - 0x0073A250 / 0x0073A2E0 / 0x00743CC0 / 0x00743F90 with their ctors and the landed second callers 0x008C48A0 / 0x008C0C00 / 0x00743990
     (IceTroll's header needs its PASS30 opt-in chain).
   - 0x00742710 / 0x00744250, whose ctor classes lack the NCreatureMode namespace: respell the class as a unit.
   - Then CModeNull, CModeBlock and CModeWalkInAllDirections.
3. **R57-2: 0x00EE9450 DebugCycle.** First establish 0x00CDD2F0 CLevelScriptNoMasterBase's retail form: is it one out-of-line copy, or a header
   inline? Then re-land it so the link holds, and land 0x00EE9450.
4. **0x00CD4A60 CalextestData and 0x009D8690 MicroThreadReturn** (R56-4: settle PActiveScript's mangled form at 0x013CA894 from the Ego_d record;
   respell its two binder spellings).
5. **Only after the 37:** the script vftable `??_7` lines (0x012CBEB4 / 0x012D45F0 / 0x012E5790 / 0x012E6E4C) with their census, and the older
   `PRIORITY beh58` lines.

## Gates for every row
- Strict headers + strict leaf.
- The relocation-symbol check.
- pk_all vs HEAD: symeq every gained pick-any copy, and normalise compiler-local labels.
- vtgate2 / vtnortti.
- hdrcheck2 `=same`, plus the includer proof.
- objcheck9 on new rows.
- A scan of every respelt symbol's retail callers.
- A link test for every stand-in kept.
- The post witness stage.

## Hand-back
- New rows in the nS1 batch form; ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
