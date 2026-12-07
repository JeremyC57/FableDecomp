# Agent DEF50 (2026-12-07): the naming lane after DEF49

You replace agent DEF49. Its sm / apa / apb / apc landed (`batches/2026-12-07_landing_def49_*`). Your worktree HEAD is the later landing commit.
**Owner (2026-12-07): "one on naming, one on the 58".** This lane does naming; the BEH lane lands the tier-1 rows.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF49.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF50`.
   - Workspace: `$S/w23/agentDEF50` (write only there).
   - Worktree: `$S/w23/wt_DEF50` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def49_sm/README.md`**: rulings Q49-1 to Q49-3 and the open list. Also its
   AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv and FLAGS.tsv.
3. **`$S/w23/agentDEF49/`** (NOTES.md, gen/, held/ap/CENSUS_CLASSIFIED.tsv), read-only. Copy what you use. Shared coordinator tools are in
   `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF49: R41-1, R52-1 with R48-1's Option S reading, R42-2, the witness self-check and the one-PDB rule.
- **Header set:** DEF49's, plus engine/CSubDefClassBase.h and the NUISystem CActionParam* headers.
  - The NScript script, NCreatureMode and CAIStateGroup headers are the BEH lane's now (BRIEF_BEH57.md).
  - Before editing any other header, check BRIEF_BEH57.md's set, and say which in NOTES.
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
  BEH57 runs at the same time.
- **Derived lines:** `??_E` slot lines are not landed.
- **No table line for a descriptive name** just to fill a witness pair (Q49-2). A missing pair is a note, not a failure.

## Scope, in order
Stop when your context runs low, and keep tool output short.
1. **Q49-1 (ruled: yes, as its own run).**
   - Both PDBs mark `~CSubDefClassBase` compiler-generated, so the implicit dtor becomes the header default (owner R1).
   - This is not add-only, so prove every landed includer (R55-3 terms: identical preprocessed output, or an object regrade with each changed
     object shown identical to HEAD or newly EQ, never newly NEQ).
   - Hold it if any includer turns NEQ, and list which.
2. **R48-3 continued.** The CActionParam `??_G` names stay unbound until no landed object would become newly NEQ.
   - Port the 20 frame-pointer objects, each with its frame-pointer pragma scoped to the row's function.
   - Test the 4 /Os objects whose copies look /O2-shaped (pragma placement).
   - Port the 8 objects the opt-in recipe fixes but DEF49 left out (see its HELD.tsv).
   - **Q49-3 is not ruled:** the 17 /O2 objects (25 copies) are not booked as debt. For each, record whether the copy is byte-identical to what
     VC7.1 /O2 emits for that inline in the row's own TU, and whether retail's linker discarded it (the retail address holds the /Os body).
     The coordinator rules on that evidence.
3. **F49-5.** sm deleted the only table line for the made-up `?g_vtbl@@3HB`. Re-witness or port the six row-local rows (0x004E3210 / 0x004E32F9 /
   0x004EBA84 / 0x004E281F / 0x004E5EEC / 0x004E4552), whichever their evidence supports.
4. **DEF49's NAME_FIXES.**
   - 0x0045C91D's made-up self (the PDB GFSerialiseMapBinaryOut is already bound).
   - 0x0041C88F (its self and the `??_7CActionParam@@6B@` binder).
   - 0x00578A8D (F49-3).
5. **The rest.** 0x005BF77D, 0x00AD94F0, DEF45's NAME_FIXES, the CTCInventoryStats FrameUpdate / ConstructScreen ports, F42-1 / F42-2, nf308,
   campaign runs 4-5, 0x0062A180 + the CWorld rows, 0x0057A28B.

## Gates and hand-back
As BRIEF_DEF49.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, runs/EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- Keep each run's head/payload.json under land_check's 400 KB limit.
- End with a short report.
