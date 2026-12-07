# Agent BEH57 (2026-12-07): the 54 remaining tier-1 rows

You replace agent BEH56. Its uIS / uHD / nS1 landed (`batches/2026-12-07_landing_beh56_*`). Your worktree HEAD is the later landing commit.

**Owner (2026-12-07): "one on naming, one on the 58".** This lane lands the unlanded tier-1 rows of the referenced queue, and the def lane does
naming. 4 of the 58 landed at landing beh56; **54 are left**: `$S/w23/tier1_left.tsv`, filtered to the rows that are still unlanded.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH56.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH57`.
   - Workspace: `$S/w23/agentBEH57` (write only there).
   - Worktree: `$S/w23/wt_BEH57` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh56_uIS/README.md`**: rulings R56-1 to R56-5 and the tier-1 count. Also its
   AGENT_NOTES.md, HELD.tsv and NAME_FIXES.tsv.
3. **`$S/w23/agentBEH56/`**, read-only: NOTES.md (the running count, the diagnoses), held/s1_ctorself, held/s2_nortti and tools/ (build_batch.py,
   allocopt.py, vtnortti.py and the rest). Copy what you use. Shared coordinator tools are in `$S/w23/tools/` (vtnortti.py is there now).

## Rules you inherit
As BRIEF_BEH56: R41-1, R51-A, R52-1 with R48-1's Option S reading, R50-4 / R53-4, and you run the post witness stage yourself.
- **Header set:** BEH56's, plus the NScript script headers and the NCreatureMode / CAIStateGroup headers the rows need.
  - Before editing a header, check it is not in BRIEF_DEF49.md's set, and say which in NOTES.
  - Header changes are add-only and `=same` on hdrcheck2.
- **New rows** land by the new-row recipe (R56-2).
  - Hand back each batch in the nS1 form: payload.json, rows.tsv, spec.tsv, VERDICTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, NEWFILES.tsv,
    HEADERS_TOUCHED.txt, PK_post.tsv, EXPECTED_MOVES.tsv.
- **Ports of landed rows** (the callee ctors) go in land_scripted format.
- **No-RTTI vftables** are gated with vtnortti.py against the bound address (R56-1). Classes with RTTI keep vtgate2.
- **T3 lines:** give the exact line to retire in T3_PULL.tsv (no header line).
- **Claims:** a stale claim on your row goes in RULINGS_NEEDED; never edit claims.
- **Derived lines:** `??_E` slot lines are not landed.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
  DEF49 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md: landed-ready / held (reason) / not attempted, out of 54.
Stop when your context runs low.
1. **0x00EEC390 CExpression_StealScript and its 8 CGlobal_ / CExpression_ siblings.** BEH56 diagnosed these; R56-1 unblocks them.
2. **The 4 script Allocs in held/s1_ctorself** (0x00D2F5F0, 0x00DCBFD0, 0x00E54260, 0x00E62730). Per R56-3, respell each callee ctor (0x00D2A820,
   0x00DC2570, 0x00E4F5B0, 0x00E5D140) to its PDB form inside the same run, with the caller census. Then the same for 0x00D84AF0 / 0x00EA8690
   (ctors 0x00D83400 / 0x00EA76E0).
3. **The 9 NCreatureMode Allocs.** Respell their callee ctors from `CThing*` to the PDB `CThing&` (R56-3; list in NAME_FIXES.tsv), then the
   Allocs. Then CModeNull, CModeBlock and CModeWalkInAllDirections.
4. **The 25 CAIStateGroup rows**, in the landing beh39 pP form, and CalextestData.
5. **0x009D8690 MicroThreadReturn (R56-4).** Settle PActiveScript's mangled form from the Ego_d record, respell the two landed binder spellings
   at 0x013CA894, then land the row.

Not in scope until the 54 are done: the `PRIORITY beh57` naming lines (0x00B2C8E0 in agentBEH56/held/uDB, 0x013B8648, the CAFile.h dead extern).

## Gates for every row
- Strict headers + strict leaf.
- The relocation-symbol check.
- pk_all vs HEAD: symeq every gained pick-any copy.
- vtgate2 / vtnortti.
- hdrcheck2 `=same`, plus the includer proof.
- objcheck9 on new rows.
- A scan of every respelt symbol's retail callers.
- A link test for every stand-in kept.
- The post witness stage.

## Hand-back
- Per batch: NOTES.md (the running count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
  HELD.tsv, EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
