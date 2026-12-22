# F6: `respell_batch build --hthin` takes callee HAND pairs (TH1, 2026-12-22)

Patch: `F6_respell_batch.patch` (against naming_batch/respell_batch.py at b9a76521cf; the file did not change up to e9ba8780e3). Apply with
`patch -p1 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py < F6_respell_batch.patch`.
Second patch, asked for in the TH1_THIN_1 review: `pl_hthin_tu_comment.patch` (pipeline5/pl_hthin.py): for a home whose lines are all edit `none`
the `// TU:` paragraph says the parent's unit compiles the function from an in-class or header-inline body and no row is edited.

## What the patch does
In the `--hthin` home branch, the `--hand` lines whose owner is the thin home are callee pairs. Each pair goes into the home's leaf map before
`leafeq.py` runs and, when the home proves, is recorded exactly as the ordinary path records a respelt pair: one LEAFEQ.tsv line per pair, a
RENAME.tsv line, and through `assemble` the TABLE_CHANGES delete / rewitness / add lines and the predicted moves. No existing check is removed
or reordered; with no HAND line for a home the code path is byte-for-byte the old one (test C).
Refusals on a pair (the home goes to LEFT.tsv):
- the ordinary path's two: the old name is bound at two targets in the row; the new name is already bound at another target (second target);
- the HEAD home object lacks the old name or the thin object lacks the new one;
- the line's address target is not the census target of the old name in this row (a line with no address takes the census target);
- closure (PLAN F2): the target would gain a spelling. Allowed only when the new name is already a census spelling of the target, or is the
  target's new self in this kit (then the home goes back if that row does not prove), or the old name leaves the target with this row (no
  other row binds it there and it is not the target's self) and the target has no PDB spelling in the tracker other than the new name.
  The last condition came from the test: 0x00674CE0's pair would have put `CArray<pair<..>>` on 0x00673E10, whose PDB self is the `vector<..>`
  constructor (the tracker read split_fixable -> split_pdb_multi in the first run of test A).

## Tests (scratch builds in wt_mc1, tool copies only; `run_tests.sh`, logs beside this file)
**(c) An existing `--hthin` kit gives identical output.** TH1_THIN_1's input (23 homes, no HAND file) built by the stock tool (at 9bea913cbc) and
by the patched tool (at 3805ffb585): `diff -r` of the two kit folders: 0 lines (`C.diff`). Both: 23 rows proven, 0 left.

**(a) P3's 14 refused homes** (test A: 43 TH1 F6 rows plus P3's 0x008FE93B; pass 1 stock without HAND: 1 of 44 proven, the one stock row; `relpair_th1.py`
wrote 50 HAND lines for 43 homes (`A.HAND.tsv`); pass 2 patched, first version of the patch: 38 of 44 proven, 80 renames, 59 table lines).
| home | stock | patched |
|---|---|---|
| 0056c820 | leafeq fails | proven (1 pair) |
| 0056cb60 | leafeq fails | proven (1 pair) |
| 0056dab0 | leafeq fails | proven (1 pair) |
| 00629060 | leafeq fails | proven (1 pair) |
| 006951a0 | leafeq fails | proven (1 pair) |
| 00709840 | leafeq fails | proven (3 pairs) |
| 007934f0 | leafeq fails | proven (2 pairs) |
| 00798330 | leafeq fails | proven (2 pairs) |
| 00b85b30 | leafeq fails | proven (1 pair) |
| 00be0bf0 | leafeq fails | proven (2 pairs) |
| 0042bec0 | leafeq fails | still refused: leafeq fails with the pair in the map (a difference beyond the callee name) |
| 008fe93b | leafeq fails | still refused: the same |
| 00476f4f | leafeq fails | refused by an existing check: a parent NEQ debt copy in the thin home is not comdat_cmp IDENTICAL to the parent's HEAD copy |
| 00594e15 | leafeq fails | refused by an existing check: a NEQ pick-any copy new in the thin home TU |
10 of the 14 prove; 4 are refused by checks that were there before. Other homes of test A: 28 more prove; 0x00766050 and 0x007660C0 are refused by
an existing check (the thin home would lose a strong external of the HEAD home; they are .cpp bodies by the line records and are off the thin
list anyway). `A1.LEFT.tsv`, `A2.LEFT.tsv`.

**(b) A wrong pair is still refused** (test B, final patch, at e9ba8780e3; `B.HAND.tsv`, `B.LEFT.final.tsv`):
| home | HAND line | result |
|---|---|---|
| 0056c820 | the right pair (control) | proven, 2 renames, 1 table line |
| 00629060 | the new name replaced by `??1CCharString@@QAE@XZ` (a real symbol, the wrong callee) | refused: second target, the name is already bound at 0099eae0 |
| 006951a0 | the right names, address target 0099eae0 instead of 0099ec30 | refused: the target is not the census target of the old name in this row |
| 00674ce0 | its real pair | refused: closure, 0x00673E10 has a PDB spelling and would get a second name |
| 0086e710 | no line (it needs one) | refused as before the patch: thin home leafeq fails |

## Not covered
The in-kit closure path (a callee row of the same kit takes the new name as its self) has no row in my pool; it is written to send the home back
when that callee row does not prove, and is untested.
