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
1. **Q50-1 (ruled: yes, with the opt-out).** Following README R1 ("a row whose bytes need the declaration keeps it"), make the implicit
   ~CSubDefClassBase the header default. Add a keep-declared opt-out macro and define it only in the rows whose bytes need it: 0x00682810,
   0x00603000, 0x00680050, 0x007CCF50, plus any others a **complete** includer census finds.
   - First prove the census complete: every landed source whose preprocessed text includes CSubDefClassBase.h, tests and Option S thin rows
     included.
   - The run lands only if no landed object becomes newly NEQ (R41-1).
2. **Q50-2 (ruled: accepted in principle; bind last).** The four CActionParam `??_G` spellings may be bound with the proven retail-discarded /O2
   copies counted as listed debt. The evidence is DEF50's q3/:
   - the /O2 inline body is byte-identical (relocations masked) to retail's own /O2 copy at 0x0054A480;
   - none of the 13 `.text` references to 0x0122F83C is an /O2 body.
   Before binding:
   - fix or hold, by name, the 4 copies that still call the dtor out of line under their rows' macros, and 0x0047E196's 2 frame-pointer copies;
   - land the 0x0054A480 / 0x0047CEF3 respells (`??_GCActionParamFloat` / `??_GCActionParamEBOOL`, FableWin) so the family is consistent.
   The binding run carries a DEBT.tsv that lists every retail-discarded copy (object, symbol, why).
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
