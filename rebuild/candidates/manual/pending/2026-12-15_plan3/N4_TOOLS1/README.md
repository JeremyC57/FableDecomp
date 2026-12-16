# N4_TOOLS1: two tools patches, LNK2005 against library members and C symbols, and definers in respell_batch's delete test

Tools kit (N4, round 1). It takes over N1's draft (N1 handed both items to N4, unapplied and untested). N4 reviewed the draft, corrected
one docstring, renumbered it, added replays and ran the test. The coordinator applies the patches; nothing is applied here.

- **Patches:** two, independent of each other. Each `git apply --check`s at `cc69e024f0`, and they apply together.
- **Test:** `test_n4_tools1.sh WT [OUT]` applies both to a clean worktree, tests them and reverses them. Its last line is
  `N4_TOOLS1_TEST_PASS` (`logs/test_n4_tools1.log`, 54 s, run at `cc69e024f0`).

| Patch | File(s) | What | Origin |
|---|---|---|---|
| `01_lnk_gained_library_and_c_symbols.patch` | `coordinator/kit/lnk_gained.py`, `coordinator/kit/land_check.sh` (`sy()`) | A row-v-library LNK2005 is counted as gained, and a C symbol is read. | N3 S1_01 run 3, FINDINGS 2026-12-16 |
| `02_respell_batch_definer_check.patch` | `naming_batch/respell_batch.py` | A table delete also needs no landed definer or referencer of the old spelling outside the kit. | N3 S1_01 (0x0041DB84), FINDINGS 2026-12-16 |

## 01: lnk_gained and step 7's `sy()`

**Before.** Both parsers required the form `X.obj : ... (decorated) already defined in Y.obj`. N3's run-3 line
`LIBC.lib(onexit.obj) : error LNK2005: _atexit already defined in 004012bc.obj` fails on two counts:

- the definer is a library member;
- `_atexit` is a C symbol, with no parenthesised decorated name.

So the gate read 0 gained, and the clash with 0x004012BC passed (both `_atexit` and `__onexit` are booked on T3).

**After.** Either side of the line may be `LIB.lib(member)` or a plain object, and the symbol may be a C name. `sy()` (step 7's
symbol count) reads C names too. A library member counts as a definer under its own key, `libc.lib(onexit.obj)`. It is never in
`--new-objs` / `--head-objs`, so it can never read as `moved`.

**Test.**

| Check | Result |
|---|---|
| The fixture (`fixtures/lib_atexit_link.log`) reads `_atexit` gained | PASS |
| Control: the unpatched parser reads nothing | PASS |
| The same clash on both sides is not gained | PASS |
| `sy()` reads `_atexit` | PASS |

**Replay.** The gate output of steps 7, 7b and the owner link comes only from these two parsers over the link logs. Every committed log
pair was read with the unpatched and the patched parsers:

- **62 pairs** across pending kits and landed batches: 57 `LINK_owners_new` / `_head` and 5 `LINK_with` / `LINK_head`. All 62 read the
  same, for both lnk_gained and `sy()`.
- Of all committed LNK2005 logs, **one** holds a line the old parser skipped: `S1_01/logs/LINK_run3_lnk2005.log`, the `_atexit` case
  itself.

So the patch changes no other kit's outcome.

## 02: respell_batch's delete test counts definers

**Before.** A `delete` was written when no census binder of (X, T) was left. A binder is a row whose graded leaf relocates to (X, T). A
row that only defines X, such as a same-TU stand-in body its own leaf does not call, is not a binder. For S1_01, 0x0041CFB2
(GetTextBySymbol) defines `?ShowErrorMessage@CManager@NUISystem@@QAEXJ@Z`, and its census pairs do not list it. So respell_batch wrote a
delete for 0x0041DB84, and gate step 3d had to stop it.

**After.** `definer_check()` runs gate step 3d's own census (`kit/orphan_check.py`) on the deletes alone:

- It runs on the worktree as the build leaves it, with only the deletes applied to `reloc_bindings.tsv`, and restores the table byte for
  byte.
- A delete whose symbol a landed row outside the kit still defines or references, and that no nohome booking clears, is dropped:
  - it is rewitnessed to the lowest such row when its witness is a kit row;
  - otherwise the line is left as it is.
- The respell itself stays. `DEFINER_KEPT.tsv` lists what was kept and why.

N4 changed N1's draft docstring, which repeated the withdrawn "census follows into a COMDAT" claim (N4_AUDIT1).

**Test.**

| Case | Result |
|---|---|
| Positive: the 0x0041DB84 delete, with kit row 0x0041E61B, becomes `rewitness ... 0041cfb2`, and an unrelated `add` passes through | PASS |
| Negative: `?CClass_dtor@@YIXPAVCClass@@@Z` at 0x0099A430, whose only binder is its kit witness, stays a delete | PASS |
| `reloc_bindings.tsv` is restored | PASS |

**Replay** (`replay/replay_definer_check.py`, `logs/replay_definer_check.log`). It ran the patched `definer_check` at the tip on every
committed kit whose TABLE_CHANGES came from respell_batch and holds a delete:

- 29 kits, 97 deletes; 26 min 54 s with 2 jobs and the shared orphan cache.
- A delete the kit had already landed was put back for the run and the table restored afterwards.
- 95 deletes are unchanged and 27 kits read the same. Two lines are kept, one in each of two kits:

| Kit | State | Kept line | Reason |
|---|---|---|---|
| N1_K6O | pending, held | `??MCCharString@@QBE_NABV0@@Z` 0x009E6530 | still defined by 226 landed objects outside the kit (0x00428494 lowest). That is why the kit is held, so this is the expected stop. |
| S2_E2X | landed 2edf33cca9, **before** step 3d existed (c7b6c3267b) | `?GetChunkInfo@C3DMeshFileEngineMaterialChunk@@UBE?AVCCharString@@XZ` 0x00AC51D0 | **0x00AC56F0** (the C3DMeshFileEngineMaterialChunk constructor, with a row-local class model) still **references** the old `?AV` spelling, as an undefined external from its vftable slot 2. The S2_E2X self is now `?BV` (`const CCharString`). Confirmed by a separate cc.py compile of 0x00AC56F0 at the tip. This is a landed orphan, a link-level unresolved name, for a fix kit. |

S1_01's committed TABLE_CHANGES already carries the hand-made `rewitness ... 0041cfb2` line, so its 10 deletes replay unchanged.

**Cost note.** `definer_check` adds one step-3d census per respell_batch build, on the deletes only:

- warm cache: seconds to about a minute;
- cold common class: minutes.

## Files

- `patches/`: the two patches.
- `test_n4_tools1.sh`: the test.
- `fixtures/lib_atexit_link.log`: N3's run-3 line, two lines of a log, no retail bytes.
- `replay/replay_definer_check.py`: the patch-02 replay harness.
- `logs/`: the test log and the replay log.
