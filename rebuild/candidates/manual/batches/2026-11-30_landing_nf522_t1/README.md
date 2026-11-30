# NF522 landing (2026-11-30): three T1 binder respells (full gates); the T1 census finished

The hand-back is in `pending/2026-11-30_nf522_handback/`, and rulings R522-1..8 are in BRIEF_NF_BATCH.md.
- 3 rows. agree_pdb 31,996 -> 31,997.
- Over two rounds, T1 has yielded 3 rows. It is kept as a census, and NF522's corrected copy replaces `naming/recipes/T1_BINDER_RESPELL.tsv`
  (the 76 spellings cut at 160 characters are restored).

## The rows (each its own unit; RENAME_MAP.tsv)
| Row | Pool line | Respell |
|---|---|---|
| 0x00646010 | 3 (R521-3) | `?LongToWideString@@YI?AVCWideString@@J@Z` -> `?GFIntToWideString@@YI?AVCWideString@@J@Z` (the local declaration and its 3 calls) |
| 0x00BDE860 | 907 | `??1CTemporaryBuffer@@QAE@XZ` -> `UAE` (the dtor made virtual in the row-local model; the stack object keeps a direct call) |
| 0x008E6940 | 1789 | `?FinishAction@CCombatActionBase@@UAEXXZ` -> `MAE` (`protected:` in the row-local model, R522-7) |

**NF522's gates (full):** vland HEAD = new; strict-leaf PASS; objgate ALL_EQ; leaf RAW_EQUAL; name_gate NO_WORSE; layout SAME; callee
differential and absolute; definer link 0 -> 0, with the plant +1 as stated.

## The coordinator's checks (`land_check.py`)
- **Controls:**
  - `pre` stopped on the open NF522 claim, then on T3 line 404 for 0x00646010.
  - The line was pulled. Line 3241 names 0x00BDE860 outside columns 2 / 3, so it was not pulled.
- **pre:**
  - the screen of the run dir and of the copy committed here: clean once `work/` and two files over 400 KB were left out (EXCLUDED.md);
  - holds: none;
  - staleness: orig/ (6 files) equals HEAD, and head/payload.json equals a fresh payload;
  - HEAD graded, with pk_all on every HEAD object.
- **R522-6:** the coordinator compiled HEAD 0x00BE8920 and saw `??1CTemporaryBuffer@@QAE@XZ` undefined in its object, so that table
  line is rewitnessed to 0x00BE8920 rather than deleted.
  - The lander drops a TABLE_CHANGES line whose witness is outside the run (GOTCHAS), so the line was applied by hand from
    HAND_TABLE_CHANGES.tsv.
  - Its note says the target is carried over from a DIFFER row.
- **land:** 3 landed, 0 held. TABLE_CHANGES: 2 deletes, both pairs already recorded under other witnesses. Multi-target lines 21 -> 21.
- **post:**
  - **pk_all `--leaf`:** 0 leaf-referenced NEQ. Two reach-only NEQ copies are each also NEQ in HEAD's object, so they are debt:
    `?GFFloatToLongFloor@@YIJM@Z` 0x0048D940 in 0x00646010, and `??1CDataInputStream@@UAE@XZ` 0x00993B10 in 0x00BDE860.
  - **Tracker:** against the post-slot-apply rec dump, with the move written first: exactly 0x00405F00 split_fixable -> agree_pdb.
    0x00A98910 stays split (0x00BE8920), and 0x00859A20 narrows 7 -> 6 spellings.
  - **Rename-only (first real run):** 3 map lines over 3 binders. HEAD and new objects are equal under the map, and each new name is
    the target's self.
    - Calibration: a planted map with one line removed now fails; it passed before the fix that checks every landed row.
    - A planted wrong `new` fails.
  - **Re-witness (slot reader):** 0 missing pairs. The control reproduces 6 of 6 table lines after the hand rewitness; before it, 1 was
    NOT_REPRODUCED.
    - Two derived slot adds (`?v00@CMovableResource`, `?v00@CObjectTypeCollection`, both from 0x00BDE860) are placeholder
      other-spelling pairs. They are not applied (RHP25-5).
- **T3:** line 404 (nf296) closed (T3_CLOSED.tsv). Line 3241 (nf377) is restored, naming 0x00BE8920 as the one binder left. Line 3100
  is unchanged.
- **Calibration count (R521-2 / R522-8):** 3 of 10 rename-only rows, with the old-spelling census.
