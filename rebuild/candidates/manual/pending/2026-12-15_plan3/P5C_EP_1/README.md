# P5C_EP_1: 70 descriptive-datum atexit thunks as thin rows of their initializers (agent C, PLAN5 round 1)

This kit takes 70 stand-in atexit thunk rows (`?GlobalMethodTailThunk_<addr>@@YIXXZ`, which bind `g_AutoTinyThunkObject_<datum>` / `AutoTinyThunkTarget::Invoke`). Each becomes an Option S thin row of its initializer, under PLAN4 ruling R1, as in P4B_EP7. Each pair's datum already carries a descriptive line (`descriptive_names.tsv`), and its landed spelling is the one good spelling. Removing the stand-in thunk binding leaves one spelling per datum.

- **Tracker moves: 140** (EXPECTED_MOVES = step 8):
  - 70 datums go split_unknown -> agree_descriptive;
  - 70 thunks go split_unknown -> standin. A `_$E2` stays open until its datum is agree_pdb / agree_proc, which is the tracker's design.
- **Pool:** the 76 thunks whose datum is the only good descriptive spelling (C1/D1 route of PLAN5 step 2). 72 were screened EQ by `ep0_screen.py` (bytes and relocation targets equal, e2_len 10) and pass `precheck.py` (no includers, no copies, no pending kit, none in RESERVED.tsv / SHARED_ROWS.tsv). 3 thunks were not pairs and 1 had the wrong shape. 0x0122A680 and 0x01229BA8 are deferred (see Known), which leaves 70.
- **Built with:** a lane copy of `plan4_lane/p4b/ep7/ep_build7.py` with only the kit path changed.
- **Checks:** DECISIONS.tsv has 70 thunk lines, `_$E2`, basis `compiler`. `decisions_check.py --pending --rows` passes.

## What the kit carries

**Rows.** 70 thin rows. Each one is:
- a `// Leaf: _$E2` header;
- one `#include "../src/compiled/..."` of the initializer's file;
- no code of its own.

Each test is a self-contained behaviour model. Both rows of each pair are owners (OWNERS.tsv, 140 lines; ROWS.txt is empty). OPTION_S.tsv has 70 thunk -> initializer lines.

**Names.** ORACLE_EDITS (38 lines) names each thunk whose PDBs carry its proc. The name is ``anonymous namespace'::`dynamic atexit destructor for 'X''`` or `dynamic atexit destructor for 'X'`. The other 32 thunks have no PDB proc and keep their catalogue name.

**TABLE_CHANGES (70 deletes).** Each `?g_AutoTinyThunkObject_<datum>@@3UAutoTinyThunkTarget@@A`, whose last binder was the thunk row (orphan check: 0 landed objects still bind them). No spelling is added.

**LEAFEQ.tsv.** Each thunk's graded COMDAT (`_$E2`) against its HEAD leaf. The map is stand-in datum -> the static, and `Invoke` -> `??1CCharString@@QAE@XZ` (or the class destructor).

**DESCRIPTIVE.tsv:** no change. The datums keep their existing descriptive lines; that is why they move to agree_descriptive.

## Gate

The gate log is `logs/land_check.log`. EXPECTED_MOVES came from the dry run at 7185f1f74a, less the deferred pairs. Step 8 at e697ef7074 matches it exactly.

Gated at e697ef7074 (third gate; the first two stopped on the two deferred pairs): **KIT_P5C_EP_1_GATES_PASS**.

| Step | Result |
|---|---|
| 1 | include_gate: 140 changed paths, 0 includer lines; 70 src/compiled includes checked |
| 3 | 70 table deletes; 0 descriptive lines; 3c: 0 respelt selves, 0 descriptive lines left on an old spelling; orphan check clean |
| 3b | residual binders 0 |
| 4 | regrade **140 / 140** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 | pk_all EQ 70, NOADDR 70, NEQ 0 |
| 6 / 6b | vtgate2: no vftables; strong-definition pre-check 0 clashes; 0 new selves |
| 7 / 7b | no new row objects (in-place kit); owner link: 140 new owner objects, LNK2005 / LNK1169 lines 0 on both sides |
| 7d | LEAFEQ PASS on all 70 thunks |
| 8 | moves **140**, expected 140; 0 addresses gain a spelling outside EXPECTED_MOVES |

## T3

- **Fixed:** none.
- **Added (T3_ADD.tsv), 3 lines:**
  - the 48 GAP_IN_RUN dynamic-initializer placements (a family line, not built; the coordinator's ruling of 2026-12-17);
  - 0x0122A680, the GSystemManager pair (below);
  - 0x01229BA8, the STrapCycle pair (below).

## Known

- **013badd8:** its descriptive line is an old style line on a compiler name. The coordinator retires it with the compiler rule.
- **Deferred:** 01229b40 waits for the tracker's per-TU shared-name rule (coordinator). Its `_$E3` leaf would make the self name `_$E3` shared with landed row 0x0121F7A0 and push that row agree_unverified -> standin. The thin row, test and kit lines are kept aside for a later kit.
- **Deferred:** 0x0122A680, the GSystemManager pair (init 0x01223FF0, datum 0x013CA618):
  - The first gate stopped at step 4 (regrade 143/144). The owner 0x01223FF0 grades HEADER_POLICY: it models CSystemManager with a local class while `engine/CSystemManager.h` exists (strict headers).
  - It needs a retype of 0x01223FF0 first (T3_ADD).
  - That kit will also delete the stand-in `?Invoke_009a5800` table line (009a5800 split_fixable -> agree_pdb).
- **Deferred:** 0x01229BA8, the STrapCycle pair (init 0x0121F074, datum 0x013BAE00):
  - The second gate passed regrade 142/142 and pk_all, then stopped at step 6b (strong-definition pre-check).
  - The initializer file 0x0121F074 also defines `?InitialiseContinuousPlay@CTCMeleeTrap@@AAEXXZ`, which is the self of landed row 0x00788198. So the thin row would define it a second time.
  - In T3_ADD.
- **FINDINGS.tsv:**
  - the clang-rename pilot line (PLAN5 5.4, dropped);
  - the ruling-1 per-module table for the four `_X` names. The generic table is P5C_TOOLS_FS.

## LEFT

Nothing from this pool.

## Landing block

- Queue subject: `land: P5C_EP_1, 70 descriptive-datum atexit thunks as thin rows of their initializers, 140 tracker moves`
- Body: `PLAN4 R1, PLAN5 lane C. Seventy stand-in atexit thunk rows become Option S thin rows of their initializers (Leaf _$E2), 38 take their PDB atexit proc names, and 70 stand-in g_AutoTinyThunkObject datum spellings are deleted; each datum is left with its one descriptive spelling. Gated at e697ef7074: 140 moves = expected.`
