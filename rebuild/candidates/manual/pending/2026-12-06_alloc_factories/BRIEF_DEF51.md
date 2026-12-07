# Agent DEF51 (2026-12-07): the naming lane after DEF50

You replace agent DEF50. Its bpb / bpa / nfa / nfb / f5 landed (`batches/2026-12-07_landing_def50_*`). Your worktree HEAD is the later landing
commit. **Owner (2026-12-07): "one on naming, one on the 58".** This lane does naming; the BEH lane lands the tier-1 rows.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF50.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF51`.
   - Workspace: `$S/w23/agentDEF51` (write only there).
   - Worktree: `$S/w23/wt_DEF51` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def50_bpb/README.md`**: rulings Q50-1 / Q50-2 and the open list. Also its
   AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv and FLAGS.tsv.
3. **`$S/w23/agentDEF50/`** (NOTES.md, gen/, held/q1, q3/, held/bp), read-only. Copy what you use.

## Rules you inherit
As BRIEF_DEF50: R41-1, R52-1 with the Option S reading, R42-2, the witness self-check (Q49-2), the one-PDB rule, and label normalisation in pk
compares.
- **Header set:** DEF50's (engine/CSubDefClassBase.h, CCountedPointer.h and the NUISystem CActionParam* headers included).
  - The NScript script, NCreatureMode and CAIStateGroup headers are the BEH lane's (BRIEF_BEH59.md).
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
  - land_check has no `--release-t3`: give the exact T3_PULL line.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. BEH59 runs at the same time.

## Scope, in order
Stop when your context runs low.
1. **Q50-1 (advisor decision, 2026-12-07): yes, with an opt-out that is debt, not retail form.**
   - Make the implicit ~CSubDefClassBase the header default, with a keep-declared opt-out macro defined only in rows that need it (DEF50's
     trial: 0x00682810, 0x00603000, 0x00680050, 0x007CCF50).
   - The opt-out rows match on a wrong model: hand back one NAME_FIXES / HELD line each ("re-port under the implicit dtor"). The header comment
     does not call the opt-out retail's shape.
   - It lands only on an object-level regrade of EVERY includer, since the flip changes every includer's preprocessed text. Reconcile the
     census first (DEF49 counted 4,224, DEF50 4,368) and say how you made it complete.
   - Verify any land_check pk flag with a one-path compile (HEAD source + HEAD header v landed pair, labels normalised).
   - No newly-NEQ object.
2. **Q50-2 (advisor decision): a defined exception, not debt. R41-1 is unchanged for everything else.** Bind the four CActionParam `??_G`
   spellings, with a copy exempt only if all three hold:
   - the row's matched leaf references that class's vftable;
   - per symbol, every exempt copy is symeq-identical, relocations included (a second shape holds that symbol's binding);
   - at least one landed object emits it EQ at the bound address.
   Also:
   - First fix the 4 out-of-line copies and 0x0047E196's 2 frame-pointer copies, or bring them back for their own ruling. They are not "held
     by name".
   - Land the 0x0054A480 / 0x0047CEF3 respells first.
   - List the exempt copies in `RETAIL_DISCARDED.tsv` (object, symbol, leaf reference, symeq hash), separate from DEBT.tsv.
3. **DEF50's held rows.**
   - 0x005A3E47 / 0x005A79E6 (HEADER_REQUESTS: engine/CThingPlayerCreature.h, include-only, which is the BEH lane's; ask in RULINGS_NEEDED).
   - The 4 C-pragma objects.
   - The F49-5 rows 0x004EBA84 / 0x004E281F / 0x004E5EEC (the member-dtor selves first).
   - 0x004292C0's made-up self → STLport `_M_increment`.
4. **The rest.** 0x005BF77D, 0x00AD94F0, DEF45's NAME_FIXES, the CTCInventoryStats FrameUpdate / ConstructScreen ports, F42-1 / F42-2, nf308,
   campaign runs 4-5, 0x0062A180 + the CWorld rows, 0x0057A28B.

## Gates and hand-back
As BRIEF_DEF50.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
